// EQ Suite — SSL 4000 G channel EQ model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The G-series (292 "pink knob") console EQ rather than the E-series:
//   * LF shelf 30..450 Hz, switchable to bell, ±17 dB
//   * LMF bell 200..2500 Hz with LMF/3 range extender, Q 0.1..3.5
//   * HMF bell 600..7000 Hz with HMFx3 range extender, Q 0.1..3.5
//   * HF shelf 1.5..16 kHz, switchable to bell, ±17 dB
//   * 18 dB/oct high-pass (16..350 Hz) and 12 dB/oct low-pass (3..22 kHz),
//     both bypassed at the fully counter-clockwise end
// Mid gain scales with Q from ±15 dB at Q 0.1 to ±20 dB at Q 3.5, as on the
// G-series module.  The line stage is a gentle console-coloured soft clip.
#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class Ssl4000GModel {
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
    const float lfF = sslLfFreq(c.sslLfFreq);
    const float lfG = sslLfGainDb(c.sslLfGain);
    const bool lfBell = c.sslLfBell > 0.5f;
    const float lmfF = sslLmfFreq(c.sslLmfFreq, c.sslLmfDiv3 > 0.5f);
    const float lmfG = sslMidGainDb(c.sslLmfGain, c.sslLmfQ);
    const float lmfQ = sslMidQ(c.sslLmfQ);
    const float hmfF = sslHmfFreq(c.sslHmfFreq, c.sslHmfMul3 > 0.5f);
    const float hmfG = sslMidGainDb(c.sslHmfGain, c.sslHmfQ);
    const float hmfQ = sslMidQ(c.sslHmfQ);
    const float hfF = sslHfFreq(c.sslHfFreq);
    const float hfG = sslHfGainDb(c.sslHfGain);
    const bool hfBell = c.sslHfBell > 0.5f;
    const float hpf = sslHpfFreq(c.sslHpf);
    const float lpf = sslLpfFreq(c.sslLpf);

    // G-series outer bands narrow with gain like the 292 variable-Q design.
    const float lfQ = lfBell ? (0.62f + 0.65f * std::min(std::fabs(lfG) / 17.0f, 1.0f))
                             : 0.70710678f;
    const float hfQ = hfBell ? (0.62f + 0.65f * std::min(std::fabs(hfG) / 17.0f, 1.0f))
                             : 0.70710678f;
    for (int ch = 0; ch < 2; ++ch) {
      lf_[ch].configure(lfBell ? BandFilter::Mode::Bell
                               : BandFilter::Mode::LowShelf,
                        lfF, lfQ, lfG, sr_);
      lmf_[ch].configure(BandFilter::Mode::Bell, lmfF, lmfQ, lmfG, sr_);
      hmf_[ch].configure(BandFilter::Mode::Bell, hmfF, hmfQ, hmfG, sr_);
      hf_[ch].configure(hfBell ? BandFilter::Mode::Bell
                               : BandFilter::Mode::HighShelf,
                        hfF, hfQ, hfG, sr_);
      hpf_[ch].configure(hpf > 0.0f ? hpf : 10.0f, 3, sr_, true);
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
    l = ampL_.process(l, 0.16f, 0.035f);
    r = ampR_.process(r, 0.16f, 0.035f);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float sr) noexcept {
    (void)sr;
    const float lfF = sslLfFreq(c.sslLfFreq);
    const float lfG = sslLfGainDb(c.sslLfGain);
    const bool lfBell = c.sslLfBell > 0.5f;
    const float lmfF = sslLmfFreq(c.sslLmfFreq, c.sslLmfDiv3 > 0.5f);
    const float lmfG = sslMidGainDb(c.sslLmfGain, c.sslLmfQ);
    const float lmfQ = sslMidQ(c.sslLmfQ);
    const float hmfF = sslHmfFreq(c.sslHmfFreq, c.sslHmfMul3 > 0.5f);
    const float hmfG = sslMidGainDb(c.sslHmfGain, c.sslHmfQ);
    const float hmfQ = sslMidQ(c.sslHmfQ);
    const float hfF = sslHfFreq(c.sslHfFreq);
    const float hfG = sslHfGainDb(c.sslHfGain);
    const bool hfBell = c.sslHfBell > 0.5f;
    const float hpf = sslHpfFreq(c.sslHpf);
    const float lpf = sslLpfFreq(c.sslLpf);
    const float lfQ = lfBell ? (0.62f + 0.65f * std::min(std::fabs(lfG) / 17.0f, 1.0f))
                             : 0.70710678f;
    const float hfQ = hfBell ? (0.62f + 0.65f * std::min(std::fabs(hfG) / 17.0f, 1.0f))
                             : 0.70710678f;
    float db = 0.0f;
    db += BandFilter::responseDb(
        lfBell ? BandFilter::Mode::Bell : BandFilter::Mode::LowShelf, lfF,
        lfQ, lfG, freq);
    db += BandFilter::responseDb(BandFilter::Mode::Bell, lmfF, lmfQ, lmfG,
                                 freq);
    db += BandFilter::responseDb(BandFilter::Mode::Bell, hmfF, hmfQ, hmfG,
                                 freq);
    db += BandFilter::responseDb(
        hfBell ? BandFilter::Mode::Bell : BandFilter::Mode::HighShelf, hfF,
        hfQ, hfG, freq);
    if (hpf > 0.0f) {
      Cascade h;
      h.configure(hpf, 3, 48000.0f, true);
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
