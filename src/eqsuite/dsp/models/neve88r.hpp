// EQ Suite — Neve 88R (88RS) model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Four overlapping fully-parametric bands from the 88RS console:
//   * LF  33..440 Hz, ±20 dB, bell/shelf switch, 88RS low/high Q (0.7 / 1.8)
//           or standard/resonant shelving (Q 0.707 / 1.35)
//   * LMF 120..2000 Hz, ±20 dB, Q 0.3..7 (1081-style full parametric mid)
//   * HMF 800..9000 Hz, ±20 dB, Q 0.3..7 (1081-style full parametric mid)
//   * HF  1.5..18 kHz, ±20 dB, bell/shelf switch and hi-Q
//   * 12 dB/oct HPF 30..300 Hz and 12 dB/oct LPF 1.5..18 kHz, bypassed at
//     the counter-clockwise end.
#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class Neve88rModel {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    ampL_.reset();
    ampR_.reset();
    reset();
  }

  void reset() noexcept {
    for (int ch = 0; ch < 2; ++ch) {
      lf_[ch].reset();
      lmf_[ch].reset();
      hmf_[ch].reset();
      hf_[ch].reset();
      hpf_[ch].reset();
      lpf_[ch].reset();
    }
  }

  void setControls(const Controls& c) noexcept {
    const float hpf = n88rHpfFreq(c.n88rHpf);
    const float lpf = n88rLpfFreq(c.n88rLpf);
    const float lfF = n88rLfFreq(c.n88rLfFreq);
    const float lfG = n88rGainDb(c.n88rLfGain);
    const bool lfShelf = c.n88rLfShelf > 0.5f;
    const bool lfHiQ = c.n88rLfHiQ > 0.5f;
    const float lmfF = n88rLmfFreq(c.n88rLmfFreq);
    const float lmfG = n88rGainDb(c.n88rLmfGain);
    const float lmfQ = n88rMidQ(c.n88rLmfQ);
    const float hmfF = n88rHmfFreq(c.n88rHmfFreq);
    const float hmfG = n88rGainDb(c.n88rHmfGain);
    const float hmfQ = n88rMidQ(c.n88rHmfQ);
    const float hfF = n88rHfFreq(c.n88rHfFreq);
    const float hfG = n88rGainDb(c.n88rHfGain);
    const bool hfShelf = c.n88rHfShelf > 0.5f;
    const bool hfHiQ = c.n88rHfHiQ > 0.5f;
    for (int ch = 0; ch < 2; ++ch) {
      lf_[ch].configure(lfShelf ? BandFilter::Mode::LowShelf
                                : BandFilter::Mode::Bell,
                        lfF, n88rOuterQ(lfShelf, lfHiQ), lfG, sr_);
      lmf_[ch].configure(BandFilter::Mode::Bell, lmfF, lmfQ, lmfG, sr_);
      hmf_[ch].configure(BandFilter::Mode::Bell, hmfF, hmfQ, hmfG, sr_);
      hf_[ch].configure(hfShelf ? BandFilter::Mode::HighShelf
                                : BandFilter::Mode::Bell,
                        hfF, n88rOuterQ(hfShelf, hfHiQ), hfG, sr_);
      hpf_[ch].configure(hpf > 0.0f ? hpf : 20.0f, 2, sr_, true);
      lpf_[ch].configure(lpf > 0.0f ? lpf : 0.49f * sr_, 2, sr_, false);
    }
    hpfOn_ = hpf > 0.0f;
    lpfOn_ = lpf > 0.0f;
  }

  inline void process(float& l, float& r) noexcept {
    if (hpfOn_) {
      l = hpf_[0].process(l);
      r = hpf_[1].process(r);
    }
    if (lpfOn_) {
      l = lpf_[0].process(l);
      r = lpf_[1].process(r);
    }
    l = lf_[0].process(l);
    l = lmf_[0].process(l);
    l = hmf_[0].process(l);
    l = hf_[0].process(l);
    r = lf_[1].process(r);
    r = lmf_[1].process(r);
    r = hmf_[1].process(r);
    r = hf_[1].process(r);
    // 88RS class-A line stage colour: very light hand at normal levels.
    l = ampL_.process(l, 0.10f, 0.03f);
    r = ampR_.process(r, 0.10f, 0.03f);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float /*sr*/) noexcept {
    const float hpf = n88rHpfFreq(c.n88rHpf);
    const float lpf = n88rLpfFreq(c.n88rLpf);
    const bool lfShelf = c.n88rLfShelf > 0.5f;
    const bool lfHiQ = c.n88rLfHiQ > 0.5f;
    const bool hfShelf = c.n88rHfShelf > 0.5f;
    const bool hfHiQ = c.n88rHfHiQ > 0.5f;
    float db = 0.0f;
    db += BandFilter::responseDb(
        lfShelf ? BandFilter::Mode::LowShelf : BandFilter::Mode::Bell,
        n88rLfFreq(c.n88rLfFreq), n88rOuterQ(lfShelf, lfHiQ),
        n88rGainDb(c.n88rLfGain), freq);
    db += BandFilter::responseDb(BandFilter::Mode::Bell,
                                 n88rLmfFreq(c.n88rLmfFreq),
                                 n88rMidQ(c.n88rLmfQ),
                                 n88rGainDb(c.n88rLmfGain), freq);
    db += BandFilter::responseDb(BandFilter::Mode::Bell,
                                 n88rHmfFreq(c.n88rHmfFreq),
                                 n88rMidQ(c.n88rHmfQ),
                                 n88rGainDb(c.n88rHmfGain), freq);
    db += BandFilter::responseDb(
        hfShelf ? BandFilter::Mode::HighShelf : BandFilter::Mode::Bell,
        n88rHfFreq(c.n88rHfFreq), n88rOuterQ(hfShelf, hfHiQ),
        n88rGainDb(c.n88rHfGain), freq);
    if (hpf > 0.0f) {
      Cascade h;
      h.configure(hpf, 2, 48000.0f, true);
      db += h.responseDb(freq, hpf);
    }
    if (lpf > 0.0f) {
      Cascade l;
      l.configure(lpf, 2, 48000.0f, false);
      db += l.responseDb(freq, lpf);
    }
    return db;
  }

private:
  float sr_ = 48000.0f;
  BandFilter lf_[2], lmf_[2], hmf_[2], hf_[2];
  Cascade hpf_[2], lpf_[2];
  bool hpfOn_ = false, lpfOn_ = false;
  AsymShaper ampL_, ampR_;
};

} // namespace eqs
