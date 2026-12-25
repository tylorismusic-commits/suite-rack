// EQ Suite — Maag EQ4 model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Six fixed bands with the EQ4's asymmetric published gain law (+15 dB boost
// / -4.5 dB cut on the five tone bands) and boost-only AIR BAND:
//   SUB 10 Hz, 40 Hz, 160 Hz, 650 Hz bells; 2.5 kHz shelf; AIR high shelf at
//   2.5 / 5 / 10 / 20 / 40 kHz with up to +20 dB.  The AIR filter is a low-Q
//   (0.5) analogue-prototype shelf so its phase shift stays modest, and its
//   response is evaluated with the true corner frequency, which extends well
//   past 20 kHz and even past a 48 kHz Nyquist (the default 4x internal rate
//   can realise the full 40 kHz position).
#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class MaagEq4Model {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    reset();
  }

  void reset() noexcept {
    for (int ch = 0; ch < 2; ++ch) {
      for (auto& f : band_[ch]) f.reset();
    }
  }

  void setControls(const Controls& c) noexcept {
    const int air = maagAirIndex(c.maagAirFreq);
    const float airG = air > 0 ? maagAirGainDb(c.maagAirGain) : 0.0f;
    const float airF = air > 0 ? kMaagAirFreq[air - 1] : 10000.0f;
    const float gains[6] = {
        maagGainDb(c.maagSub),  maagGainDb(c.maag40),  maagGainDb(c.maag160),
        maagGainDb(c.maag650),  maagGainDb(c.maag2500), airG};
    const float freqs[6] = {10.0f, 40.0f, 160.0f, 650.0f, 2500.0f, airF};
    const BandFilter::Mode modes[6] = {
        BandFilter::Mode::Bell,      BandFilter::Mode::Bell,
        BandFilter::Mode::Bell,      BandFilter::Mode::Bell,
        BandFilter::Mode::HighShelf, BandFilter::Mode::HighShelf};
    const float qs[6] = {0.70f, 0.78f, 0.80f, 0.82f, 0.62f, 0.50f};
    for (int ch = 0; ch < 2; ++ch) {
      for (int b = 0; b < 6; ++b) {
        // The 2.5 kHz band is a shelf on the hardware; the other fixed bands
        // are broad bells.
        band_[ch][b].configure(modes[b], freqs[b], qs[b], gains[b], sr_);
      }
    }
    airOn_ = air > 0 && airG > 0.0001f;
  }

  inline void process(float& l, float& r) noexcept {
    for (int b = 0; b < 6; ++b) {
      if (b == 5 && !airOn_) continue;
      l = band_[0][b].process(l);
      r = band_[1][b].process(r);
    }
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float /*sr*/) noexcept {
    const int air = maagAirIndex(c.maagAirFreq);
    const float airG = air > 0 ? maagAirGainDb(c.maagAirGain) : 0.0f;
    const float airF = air > 0 ? kMaagAirFreq[air - 1] : 10000.0f;
    const float gains[6] = {
        maagGainDb(c.maagSub),  maagGainDb(c.maag40),  maagGainDb(c.maag160),
        maagGainDb(c.maag650),  maagGainDb(c.maag2500), airG};
    const float freqs[6] = {10.0f, 40.0f, 160.0f, 650.0f, 2500.0f, airF};
    const BandFilter::Mode modes[6] = {
        BandFilter::Mode::Bell,      BandFilter::Mode::Bell,
        BandFilter::Mode::Bell,      BandFilter::Mode::Bell,
        BandFilter::Mode::HighShelf, BandFilter::Mode::HighShelf};
    const float qs[6] = {0.70f, 0.78f, 0.80f, 0.82f, 0.62f, 0.50f};
    float db = 0.0f;
    for (int b = 0; b < 6; ++b) {
      if (b == 5 && air == 0) continue;
      db += BandFilter::responseDb(modes[b], freqs[b], qs[b], gains[b], freq);
    }
    return db;
  }

private:
  float sr_ = 48000.0f;
  BandFilter band_[2][6];
  bool airOn_ = false;
};

} // namespace eqs
