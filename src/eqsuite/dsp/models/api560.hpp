// EQ Suite — API 560 10-band graphic model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Ten one-octave peaking bands (31 Hz .. 16 kHz) in series.  Each band uses
// the published proportional-Q law: broad around 0 dB, narrowing toward the
// ±12 dB extremes, with a per-centre Q table.  The output stage models the
// discrete 2520 op-amp's asymmetric saturation, driven by the highest band
// gain so a flat setting stays clean.
#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

class Api560Model {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    satL_.reset();
    satR_.reset();
    reset();
    dirty_ = true;
  }

  void reset() noexcept {
    for (auto& ch : bands_) {
      for (auto& f : ch) f.reset();
    }
  }

  void setControls(const Controls& c) noexcept {
    float maxAbs = 0.0f;
    for (int i = 0; i < 10; ++i) {
      const float db = api560GainDb(c.g560[i]);
      maxAbs = std::max(maxAbs, std::fabs(db));
      const float q = api560Q(i, db);
      for (int ch = 0; ch < 2; ++ch) {
        bands_[ch][i].configure(BandFilter::Mode::Bell, k560Freq[i], q, db,
                                sr_);
      }
    }
    const float drive =
        0.08f + 1.25f * std::pow(maxAbs / 12.0f, 1.25f);
    satK_ = drive;
    (void)c;
  }

  inline void process(float& l, float& r) noexcept {
    for (int i = 0; i < 10; ++i) {
      l = bands_[0][i].process(l);
      r = bands_[1][i].process(r);
    }
    // API 2520 stage: asymmetrical tanh with ADAA (odd + even harmonics).
    l = satL_.process(l, satK_, 0.055f);
    r = satR_.process(r, satK_, 0.055f);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq, float /*sr*/) noexcept {
    float sum = 0.0f;
    for (int i = 0; i < 10; ++i) {
      const float db = api560GainDb(c.g560[i]);
      sum += BandFilter::responseDb(BandFilter::Mode::Bell, k560Freq[i],
                                    api560Q(i, db), db, freq);
    }
    return sum;
  }

private:
  float sr_ = 48000.0f;
  BandFilter bands_[2][10];
  AsymShaper satL_;
  AsymShaper satR_;
  float satK_ = 0.1f;
  bool dirty_ = true;
};

} // namespace eqs
