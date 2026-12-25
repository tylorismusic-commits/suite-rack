// EQ Suite — Neve 1073 model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Three-band inductor EQ with the published AMS Neve tables:
//   * High: fixed 12 kHz shelf, ±16 dB
//   * Mid:  360/700/1.6k/3.2k/4.8k/7.2k bell, ±18 dB, fixed Q that rises
//           with frequency and narrows slightly with gain
//   * Low:  35/60/110/220 Hz shelf, ±16 dB
//   * HPF:  18 dB/oct at 50/80/160/300 Hz
// The optional input-transformer stage (toggle + drive) models iron
// saturation ahead of the EQ, as when driving the 1073 mic input.
#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class Neve1073Model {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    xfmrL_.reset();
    xfmrR_.reset();
    reset();
  }

  void reset() noexcept {
    for (int ch = 0; ch < 2; ++ch) {
      low_[ch].reset();
      mid_[ch].reset();
      high_[ch].reset();
      hpf_[ch].reset();
    }
  }

  void setControls(const Controls& c) noexcept {
    const int hpfI = std::clamp(static_cast<int>(std::lround(c.n1073Hpf)), 0, 4);
    const int lowI = std::clamp(static_cast<int>(std::lround(c.n1073LowFreq)), 0, 3);
    const int midI = std::clamp(static_cast<int>(std::lround(c.n1073MidFreq)), 0, 5);
    const float lowG = n1073LowGainDb(c.n1073LowGain);
    const float midG = n1073MidGainDb(c.n1073MidGain);
    const float highG = n1073HighGainDb(c.n1073HighGain);
    const float midQ = n1073MidQFor(midI, midG);
    for (int ch = 0; ch < 2; ++ch) {
      low_[ch].configure(BandFilter::Mode::LowShelf, k1073Low[lowI], 0.7071f,
                         lowG, sr_);
      mid_[ch].configure(BandFilter::Mode::Bell, k1073Mid[midI], midQ, midG,
                         sr_);
      high_[ch].configure(BandFilter::Mode::HighShelf, 12000.0f, 0.68f,
                          highG, sr_);
      hpf_[ch].configure(hpfI == 0 ? 20.0f : k1073Hpf[hpfI - 1], 3, sr_, true);
    }
    hpfOn_ = hpfI > 0;
    xfmrOn_ = c.n1073Xfmr > 0.5f;
    xfmrK_ = n1073XfmrDrive(c.n1073Drive);
  }

  inline void process(float& l, float& r) noexcept {
    if (xfmrOn_) {
      l = xfmrL_.process(l, xfmrK_, 0.085f);
      r = xfmrR_.process(r, xfmrK_, 0.085f);
    }
    if (hpfOn_) {
      l = hpf_[0].process(l);
      r = hpf_[1].process(r);
    }
    l = low_[0].process(l);
    l = mid_[0].process(l);
    l = high_[0].process(l);
    r = low_[1].process(r);
    r = mid_[1].process(r);
    r = high_[1].process(r);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float /*sr*/) noexcept {
    const int hpfI = std::clamp(static_cast<int>(std::lround(c.n1073Hpf)), 0, 4);
    const int lowI = std::clamp(static_cast<int>(std::lround(c.n1073LowFreq)), 0, 3);
    const int midI = std::clamp(static_cast<int>(std::lround(c.n1073MidFreq)), 0, 5);
    const float lowG = n1073LowGainDb(c.n1073LowGain);
    const float midG = n1073MidGainDb(c.n1073MidGain);
    const float highG = n1073HighGainDb(c.n1073HighGain);
    const float midQ = n1073MidQFor(midI, midG);
    float db = 0.0f;
    db += BandFilter::responseDb(BandFilter::Mode::LowShelf, k1073Low[lowI],
                                 0.7071f, lowG, freq);
    db += BandFilter::responseDb(BandFilter::Mode::Bell, k1073Mid[midI], midQ,
                                 midG, freq);
    db += BandFilter::responseDb(BandFilter::Mode::HighShelf, 12000.0f, 0.68f,
                                 highG, freq);
    if (hpfI > 0) {
      Cascade h;
      h.configure(k1073Hpf[hpfI - 1], 3, 48000.0f, true);
      db += h.responseDb(freq, k1073Hpf[hpfI - 1]);
    }
    return db;
  }

private:
  float sr_ = 48000.0f;
  BandFilter low_[2], mid_[2], high_[2];
  Cascade hpf_[2];
  bool hpfOn_ = false;
  bool xfmrOn_ = false;
  float xfmrK_ = 1.0f;
  AsymShaper xfmrL_, xfmrR_;
};

} // namespace eqs
