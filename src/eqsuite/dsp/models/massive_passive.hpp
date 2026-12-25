// EQ Suite — Manley Massive Passive model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Four parallel passive bands.  Every band filter reads the same input and
// its shaped delta is summed with the dry path, so bands never feed each
// other: boosting the same frequency on several bands cannot multiply up the
// way a series EQ does.  A passive-network normaliser caps the summed boost
// and cut at the hardware's ±20 dB; overlapping bands therefore behave like
// the passive network rather than stacking without limit.
//
// Per band: Boost/Out/Cut, Bell/Shelf, 11 switched frequencies, 0..20 dB gain,
// Bandwidth (bell Q / shelf resonance) with the hardware's gain-vs-bandwidth
// interaction.  In shelf mode turning Bandwidth up introduces the reverse
// resonant bell at the labelled frequency.  HPF 22/39/68/120/220 Hz (18 dB/oct)
// and LPF 6/7.5/9/12/18 kHz (18/24/60 dB/oct) follow the EQ.
#pragma once

#include <algorithm>
#include <cmath>
#include <complex>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class MassivePassiveModel {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    ampL_.reset();
    ampR_.reset();
    reset();
    primed_ = false;
  }

  void reset() noexcept {
    for (int ch = 0; ch < 2; ++ch) {
      for (int b = 0; b < 4; ++b) {
        main_[ch][b].reset();
        dip_[ch][b].reset();
      }
      hpf_[ch].reset();
      lpf_[ch].reset();
    }
  }

  void setControls(const Controls& c) noexcept {
    if (primed_ && sameControls(c, last_)) {
      return;
    }
    last_ = c;
    primed_ = true;
    BandSetup bs[4];
    for (int b = 0; b < 4; ++b) bs[b] = setupBand(c, b);
    for (int ch = 0; ch < 2; ++ch) {
      for (int b = 0; b < 4; ++b) {
        const BandSetup& s = bs[b];
        main_[ch][b].configure(s.mode, s.freq, s.q, s.mainGainDb, sr_);
        dip_[ch][b].configure(BandFilter::Mode::Bell, s.freq, 2.5f,
                              s.dipGainDb, sr_);
      }
      const float hpf = mppHpfFreq(c.mppHpf);
      const float lpf = mppLpfFreq(c.mppLpf);
      hpf_[ch].configure(hpf > 0.0f ? hpf : 20.0f, 3, sr_, true);
      lpf_[ch].configure(lpf > 0.0f ? lpf : 0.49f * sr_,
                         mppLpfSlopeOct(c.mppLpf), sr_, false);
    }
    hpfOn_ = mppHpfFreq(c.mppHpf) > 0.0f;
    lpfOn_ = mppLpfFreq(c.mppLpf) > 0.0f;
    parallelScale_ = scaleFor(c);
  }

  inline void process(float& l, float& r) noexcept {
    auto run = [](BandFilter (&main)[4], BandFilter (&dip)[4], float x,
                  float scale) noexcept {
      float sum = 0.0f;
      for (int b = 0; b < 4; ++b) {
        const float m = main[b].process(x) - x;
        const float d = dip[b].process(x) - x;
        sum += m + d;
      }
      return x + sum * scale;
    };
    l = run(main_[0], dip_[0], l, parallelScale_);
    r = run(main_[1], dip_[1], r, parallelScale_);
    if (hpfOn_) {
      l = hpf_[0].process(l);
      r = hpf_[1].process(r);
    }
    if (lpfOn_) {
      l = lpf_[0].process(l);
      r = lpf_[1].process(r);
    }
    l = ampL_.process(l, 0.12f, 0.035f);
    r = ampR_.process(r, 0.12f, 0.035f);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float /*sr*/) noexcept {
    BandSetup bs[4];
    for (int b = 0; b < 4; ++b) bs[b] = setupBand(c, b);
    const float scale = scaleFor(c);
    std::complex<float> h(1.0f, 0.0f);
    for (int b = 0; b < 4; ++b) {
      const BandSetup& s = bs[b];
      const auto hm = BandFilter::transfer(s.mode, s.freq, s.q, s.mainGainDb,
                                           freq);
      const auto hd =
          BandFilter::transfer(BandFilter::Mode::Bell, s.freq, 2.5f,
                               s.dipGainDb, freq);
      h += scale * ((hm - 1.0f) + (hd - 1.0f));
    }
    float db = 20.0f * std::log10(std::max(std::abs(h), 1.0e-6f));
    const float hpf = mppHpfFreq(c.mppHpf);
    const float lpf = mppLpfFreq(c.mppLpf);
    if (hpf > 0.0f) {
      Cascade hc;
      hc.configure(hpf, 3, 48000.0f, true);
      db += hc.responseDb(freq, hpf);
    }
    if (lpf > 0.0f) {
      Cascade lc;
      lc.configure(lpf, mppLpfSlopeOct(c.mppLpf), 48000.0f, false);
      db += lc.responseDb(freq, lpf);
    }
    return db;
  }

private:
  struct BandSetup {
    BandFilter::Mode mode = BandFilter::Mode::Bell;
    float freq = 1000.0f;
    float q = 1.0f;
    float mainGainDb = 0.0f;
    float dipGainDb = 0.0f;
  };

  static BandSetup setupBand(const Controls& c, int b) noexcept {
    BandSetup s;
    const int mode = mppMode(c.mppMode[b]);
    s.freq = mppFreq(b, c.mppFreq[b]);
    const float bw = clamp01(c.mppBw[b]);
    const float rawGain = mppGainDb(c.mppGain[b]);
    const bool shelf = c.mppShelf[b] > 0.5f;
    s.q = shelf ? mppShelfQ(bw) : mppBellQ(bw);
    if (mode == 0) {
      s.mainGainDb = 0.0f;
      s.dipGainDb = 0.0f;
      s.mode = shelf ? (b < 2 ? BandFilter::Mode::LowShelf
                              : BandFilter::Mode::HighShelf)
                     : BandFilter::Mode::Bell;
      return s;
    }
    const float sign = mode == 1 ? 1.0f : -1.0f;
    if (shelf) {
      s.mode = b < 2 ? BandFilter::Mode::LowShelf
                     : BandFilter::Mode::HighShelf;
      s.mainGainDb = sign * mppShelfGainDb(rawGain, bw);
      s.dipGainDb = -sign * mppShelfDipDb(rawGain, bw);
    } else {
      s.mode = BandFilter::Mode::Bell;
      s.mainGainDb = sign * mppBellGainDb(rawGain, bw);
      s.dipGainDb = 0.0f;
    }
    return s;
  }

  // Passive-network normaliser: finds the largest boost and cut the summed
  // parallel branches would produce and scales the band deltas so the total
  // stays within ±20 dB.  A single active band is never attenuated.
  static float scaleFor(const Controls& c) noexcept {
    BandSetup bs[4];
    for (int b = 0; b < 4; ++b) bs[b] = setupBand(c, b);
    float probe[20];
    int n = 0;
    for (int i = 0; i < 12; ++i) {
      const float t = static_cast<float>(i) / 11.0f;
      probe[n++] = 20.0f * std::pow(1000.0f, t);
    }
    for (int b = 0; b < 4; ++b) {
      probe[n++] = bs[b].freq;
      probe[n++] = bs[b].freq * 0.5f;
    }
    float maxMag = 0.0f;
    float minMag = 1.0e9f;
    for (int i = 0; i < n; ++i) {
      std::complex<float> h(1.0f, 0.0f);
      for (int b = 0; b < 4; ++b) {
        const BandSetup& s = bs[b];
        const auto hm = BandFilter::transfer(s.mode, s.freq, s.q,
                                             s.mainGainDb, probe[i]);
        const auto hd = BandFilter::transfer(BandFilter::Mode::Bell, s.freq,
                                             2.5f, s.dipGainDb, probe[i]);
        h += (hm - 1.0f) + (hd - 1.0f);
      }
      const float mag = std::abs(h);
      maxMag = std::max(maxMag, mag);
      minMag = std::min(minMag, mag);
    }
    float scale = 1.0f;
    if (maxMag > 10.0f) {
      scale = std::min(scale, 9.0f / std::max(1.0e-3f, maxMag - 1.0f));
    }
    if (minMag < 0.1f) {
      scale = std::min(scale, 0.9f / std::max(1.0e-3f, 1.0f - minMag));
    }
    return std::clamp(scale, 0.05f, 1.0f);
  }

  static bool sameControls(const Controls& a, const Controls& b) noexcept {
    if (a.mppHpf != b.mppHpf || a.mppLpf != b.mppLpf) return false;
    for (int i = 0; i < 4; ++i) {
      if (a.mppMode[i] != b.mppMode[i] || a.mppFreq[i] != b.mppFreq[i] ||
          a.mppGain[i] != b.mppGain[i] || a.mppShelf[i] != b.mppShelf[i] ||
          a.mppBw[i] != b.mppBw[i]) {
        return false;
      }
    }
    return true;
  }

  float sr_ = 48000.0f;
  BandFilter main_[2][4];
  BandFilter dip_[2][4];
  Cascade hpf_[2], lpf_[2];
  bool hpfOn_ = false, lpfOn_ = false;
  float parallelScale_ = 1.0f;
  Controls last_;
  bool primed_ = false;
  AsymShaper ampL_, ampR_;
};

} // namespace eqs
