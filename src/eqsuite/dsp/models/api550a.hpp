// EQ Suite — API 550A model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Three stepped bands with API's switch-selected centres:
//   LF: 30/40/50/100/200/300/400 Hz, shelf or bell
//   MF: 200/400/600/800/1.5k/3k/5k Hz, bell
//   HF: 2.5k/5k/7k/10k/12.5k/15k/20k Hz, shelf or bell
// Gain is the hardware's stepped law: 0, ±2, ±4, ±6, ±9, ±12 dB.
// Proportional Q widens the low-gain curves and narrows them at ±12 dB; the
// discrete 2520 output stage adds its asymmetric saturation as the band
// gains rise.  The 50 Hz–15 kHz band-pass switch sits ahead of the EQ.
#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class Api550aModel {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    reset();
    for (int ch = 0; ch < 2; ++ch) {
      bpL_[ch].configure(50.0f, 2, sr_, true);
      bpR_[ch].configure(15000.0f, 2, sr_, false);
    }
  }

  void reset() noexcept {
    for (int ch = 0; ch < 2; ++ch) {
      lf_[ch].reset();
      mf_[ch].reset();
      hf_[ch].reset();
      bpL_[ch].reset();
      bpR_[ch].reset();
    }
    satL_.reset();
    satR_.reset();
  }

  void setControls(const Controls& c) noexcept {
    const int lfI = std::clamp(static_cast<int>(std::lround(c.api550aLfFreq)), 0, 6);
    const int mfI = std::clamp(static_cast<int>(std::lround(c.api550aMfFreq)), 0, 6);
    const int hfI = std::clamp(static_cast<int>(std::lround(c.api550aHfFreq)), 0, 6);
    const float lfG = api550aGainDb(c.api550aLfGain);
    const float mfG = api550aGainDb(c.api550aMfGain);
    const float hfG = api550aGainDb(c.api550aHfGain);
    const bool lfShelf = c.api550aLfShelf > 0.5f;
    const bool hfShelf = c.api550aHfShelf > 0.5f;
    const float lfQ = lfShelf ? api550aShelfQ(lfG) : api550aBellQ(0, lfG);
    const float mfQ = api550aBellQ(1, mfG);
    const float hfQ = hfShelf ? api550aShelfQ(hfG) : api550aBellQ(2, hfG);
    for (int ch = 0; ch < 2; ++ch) {
      lf_[ch].configure(lfShelf ? BandFilter::Mode::LowShelf
                                : BandFilter::Mode::Bell,
                        k550aLf[lfI], lfQ, lfG, sr_);
      mf_[ch].configure(BandFilter::Mode::Bell, k550aMf[mfI], mfQ, mfG, sr_);
      hf_[ch].configure(hfShelf ? BandFilter::Mode::HighShelf
                                : BandFilter::Mode::Bell,
                        k550aHf[hfI], hfQ, hfG, sr_);
    }
    maxAbsGain_ = std::max({std::fabs(lfG), std::fabs(mfG), std::fabs(hfG)});
    satK_ = api550aSatDrive(maxAbsGain_);
    bpOn_ = c.api550aBp > 0.5f;
  }

  inline void process(float& l, float& r) noexcept {
    if (bpOn_) {
      l = bpR_[0].process(bpL_[0].process(l));
      r = bpR_[1].process(bpL_[1].process(r));
    }
    l = hf_[0].process(mf_[0].process(lf_[0].process(l)));
    r = hf_[1].process(mf_[1].process(lf_[1].process(r)));
    // 2520 op-amp character; drive follows the largest selected boost/cut.
    l = satL_.process(l, satK_, 0.065f);
    r = satR_.process(r, satK_, 0.065f);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float /*sr*/) noexcept {
    const int lfI = std::clamp(static_cast<int>(std::lround(c.api550aLfFreq)), 0, 6);
    const int mfI = std::clamp(static_cast<int>(std::lround(c.api550aMfFreq)), 0, 6);
    const int hfI = std::clamp(static_cast<int>(std::lround(c.api550aHfFreq)), 0, 6);
    const float lfG = api550aGainDb(c.api550aLfGain);
    const float mfG = api550aGainDb(c.api550aMfGain);
    const float hfG = api550aGainDb(c.api550aHfGain);
    const bool lfShelf = c.api550aLfShelf > 0.5f;
    const bool hfShelf = c.api550aHfShelf > 0.5f;
    const float lfQ = lfShelf ? api550aShelfQ(lfG) : api550aBellQ(0, lfG);
    const float mfQ = api550aBellQ(1, mfG);
    const float hfQ = hfShelf ? api550aShelfQ(hfG) : api550aBellQ(2, hfG);
    float db = 0.0f;
    db += BandFilter::responseDb(
        lfShelf ? BandFilter::Mode::LowShelf : BandFilter::Mode::Bell,
        k550aLf[lfI], lfQ, lfG, freq);
    db += BandFilter::responseDb(BandFilter::Mode::Bell, k550aMf[mfI], mfQ,
                                 mfG, freq);
    db += BandFilter::responseDb(
        hfShelf ? BandFilter::Mode::HighShelf : BandFilter::Mode::Bell,
        k550aHf[hfI], hfQ, hfG, freq);
    if (c.api550aBp > 0.5f) {
      Cascade h, l;
      h.configure(50.0f, 2, 48000.0f, true);
      l.configure(15000.0f, 2, 48000.0f, false);
      db += h.responseDb(freq, 50.0f);
      db += l.responseDb(freq, 15000.0f);
    }
    return db;
  }

private:
  float sr_ = 48000.0f;
  BandFilter lf_[2], mf_[2], hf_[2];
  Cascade bpL_[2], bpR_[2];
  bool bpOn_ = false;
  float maxAbsGain_ = 0.0f;
  float satK_ = 0.2f;
  AsymShaper satL_, satR_;
};

} // namespace eqs
