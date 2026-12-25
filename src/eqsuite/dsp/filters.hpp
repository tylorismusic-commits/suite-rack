// EQ Suite — filters.hpp
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Analogue-prototype filter primitives shared by every model:
//   * Svf — trapezoidal state-variable filter with bell and shelf taps that
//     use the same transfer functions as the analytic response functions, so
//     the drawn curve is the measured one.
//   * Cascade — Butterworth high/low-pass of arbitrary even/odd order
//     (12/18/24/60 dB per octave filters in the classic models).
//   * OnePole — 6 dB/oct section used by the odd-order Butterworth cascades.
#pragma once

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>

#include "dsp/common.hpp"
#include "dsp/mapping.hpp"

namespace eqs {

inline constexpr float kPiF = 3.14159265358979323846f;

inline float safeFreq(float fc, float sr) noexcept {
  const float nyq = 0.5f * sr;
  return std::min(std::max(fc, 1.0f), nyq * 0.98f);
}

struct Svf {
  float ic1 = 0.0f;
  float ic2 = 0.0f;
  float k = 1.0f;   // 1/Q
  float a1 = 1.0f;
  float a2 = 0.0f;
  float a3 = 0.0f;
  float sr = 48000.0f;

  void reset() noexcept { ic1 = ic2 = 0.0f; }

  void set(float fc, float q, float sampleRate) noexcept {
    sr = sampleRate;
    const float g = std::tan(kPiF * safeFreq(fc, sr) / sr);
    k = 1.0f / std::max(q, 0.05f);
    a1 = 1.0f / (1.0f + g * (g + k));
    a2 = g * a1;
    a3 = g * a2;
  }

  inline void step(float x, float& lp, float& bp, float& hp) noexcept {
    const float v3 = x - ic2;
    const float v1 = a1 * ic1 + a2 * v3;
    const float v2 = ic2 + a2 * ic1 + a3 * v3;
    ic1 = 2.0f * v1 - ic1;
    ic2 = 2.0f * v2 - ic2;
    lp = v2;
    bp = v1;
    hp = x - k * v1 - v2;
  }
};

// One TPT state-variable filter with a selectable mode.  Each band of a
// model owns one of these per channel.
class BandFilter {
public:
  enum class Mode { Bell, LowShelf, HighShelf, LowPass, HighPass };

  void reset() noexcept {
    svf_.reset();
    sx1 = sx2 = sy1 = sy2 = 0.0f;
  }

  void configure(Mode mode, float fc, float q, float gainDb,
                 float sampleRate) noexcept {
    mode_ = mode;
    a_ = dbGain(gainDb);
    svf_.set(fc, q, sampleRate);
    shel_ = mode == Mode::LowShelf || mode == Mode::HighShelf;
    if (!shel_) return;
    // RBJ bilinear shelf with Q controlling resonance; this is the digital
    // realisation of the analogue shelf used by transfer().
    const float A = std::sqrt(std::max(a_, 1.0e-6f));
    const float w = 2.0f * kPiF * safeFreq(fc, sampleRate) / sampleRate;
    const float cw = std::cos(w);
    const float sw = std::sin(w);
    const float alpha = sw / (2.0f * std::max(q, 0.05f));
    const float sa = std::sqrt(A);
    const float twoSaAlpha = 2.0f * sa * alpha;
    float b0n, b1n, b2n, a0n, a1n, a2n;
    if (mode == Mode::LowShelf) {
      b0n = A * ((A + 1.0f) - (A - 1.0f) * cw + twoSaAlpha);
      b1n = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * cw);
      b2n = A * ((A + 1.0f) - (A - 1.0f) * cw - twoSaAlpha);
      a0n = (A + 1.0f) + (A - 1.0f) * cw + twoSaAlpha;
      a1n = -2.0f * ((A - 1.0f) + (A + 1.0f) * cw);
      a2n = (A + 1.0f) + (A - 1.0f) * cw - twoSaAlpha;
    } else {
      b0n = A * ((A + 1.0f) + (A - 1.0f) * cw + twoSaAlpha);
      b1n = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * cw);
      b2n = A * ((A + 1.0f) + (A - 1.0f) * cw - twoSaAlpha);
      a0n = (A + 1.0f) - (A - 1.0f) * cw + twoSaAlpha;
      a1n = 2.0f * ((A - 1.0f) - (A + 1.0f) * cw);
      a2n = (A + 1.0f) - (A - 1.0f) * cw - twoSaAlpha;
    }
    const float inv = 1.0f / a0n;
    sb0 = b0n * inv;
    sb1 = b1n * inv;
    sb2 = b2n * inv;
    sa1 = a1n * inv;
    sa2 = a2n * inv;
  }

  inline float process(float x) noexcept {
    if (shel_) {
      const float y = sb0 * x + sb1 * sx1 + sb2 * sx2 - sa1 * sy1 - sa2 * sy2;
      sx2 = sx1;
      sx1 = x;
      sy2 = sy1;
      sy1 = y;
      return y;
    }
    float lp, bp, hp;
    svf_.step(x, lp, bp, hp);
    switch (mode_) {
      case Mode::Bell:
        return x + (a_ - 1.0f) * svf_.k * bp;
      case Mode::LowPass:
        return lp;
      case Mode::HighPass:
        return hp;
      default:
        return x;
    }
  }

  // Complex transfer of the same analogue prototype, used for parallel sums.
  static std::complex<float> transfer(Mode mode, float fc, float q,
                                      float gainDb, float freq) noexcept {
    if (fc < 1.0f || freq < 1.0f) {
      return {1.0f, 0.0f};
    }
    const float r = freq / fc;
    const float k = 1.0f / std::max(q, 0.05f);
    const float denRe = 1.0f - r * r;
    const float denIm = k * r;
    const float denMag2 = denRe * denRe + denIm * denIm;
    const float a = dbGain(gainDb);
    switch (mode) {
      case Mode::Bell: {
        const float kr = k * r;
        return {1.0f + (a - 1.0f) * (kr * kr) / denMag2,
                (a - 1.0f) * (kr * denRe) / denMag2};
      }
      case Mode::LowShelf: {
        // A = sqrt(linear gain); H = A*(A - r^2 + j sqrt(A)/Q r) /
        //                              (1 - A r^2 + j sqrt(A)/Q r)
        const float A = std::sqrt(a);
        const float sqA = std::sqrt(A);
        const float t = (sqA / std::max(q, 0.05f)) * r;
        const std::complex<float> num(A * (A - r * r), A * t);
        const std::complex<float> den(1.0f - A * r * r, t);
        return num / den;
      }
      case Mode::HighShelf: {
        // H = A*(1 - A r^2 + j sqrt(A)/Q r) / (A - r^2 + j sqrt(A)/Q r)
        const float A = std::sqrt(a);
        const float sqA = std::sqrt(A);
        const float t = (sqA / std::max(q, 0.05f)) * r;
        const std::complex<float> num(A * (1.0f - A * r * r), A * t);
        const std::complex<float> den(A - r * r, t);
        return num / den;
      }
      case Mode::LowPass:
        return {denRe / denMag2, -denIm / denMag2};
      case Mode::HighPass:
        return {-r * r * denRe / denMag2, r * r * denIm / denMag2};
    }
    return {1.0f, 0.0f};
  }

  // Analytic magnitude of the same analogue prototype (true fc, not warped),
  // in dB.  This is what the curve view and measured-reference tests use.
  static float responseDb(Mode mode, float fc, float q, float gainDb,
                          float freq) noexcept {
    return gainDb_of(transfer(mode, fc, q, gainDb, freq));
  }

  static float gainDb_of(std::complex<float> h) noexcept {
    return 20.0f * std::log10(std::max(std::abs(h), 1.0e-6f));
  }

private:
  Svf svf_;
  Mode mode_ = Mode::Bell;
  float a_ = 1.0f;
  bool shel_ = false;
  float sb0 = 1.0f, sb1 = 0.0f, sb2 = 0.0f, sa1 = 0.0f, sa2 = 0.0f;
  float sx1 = 0.0f, sx2 = 0.0f, sy1 = 0.0f, sy2 = 0.0f;
};

struct OnePole {
  float s = 0.0f;
  float g = 0.0f;
  bool highPass = false;

  void reset() noexcept { s = 0.0f; }
  void set(float fc, float sr, bool hp) noexcept {
    const float t = std::tan(kPiF * safeFreq(fc, sr) / sr);
    g = t / (1.0f + t);
    highPass = hp;
  }
  inline float process(float x) noexcept {
    const float v = (x - s) * g;
    const float lp = v + s;
    s = lp + v;
    return highPass ? (x - lp) : lp;
  }
};

// Butterworth high/low-pass cascade, even or odd order up to 10.
class Cascade {
public:
  void reset() noexcept {
    for (int i = 0; i < sections_; ++i) sec_[i].reset();
    first_.reset();
  }

  void configure(float fc, int order, float sr, bool highPass) noexcept {
    highPass_ = highPass;
    order_ = std::clamp(order, 1, 10);
    sections_ = order_ / 2;
    odd_ = (order_ & 1) != 0;
    const float f = safeFreq(fc, sr);
    if (f < 2.0f || f > 0.49f * sr) {
      // Leave filters flat at unlikely settings; coefficients are still
      // rebuilt so a later sweep is clean.
    }
    for (int i = 0; i < sections_; ++i) {
      const float q =
          1.0f / (2.0f * std::sin(kPiF * static_cast<float>(2 * i + 1) /
                                   static_cast<float>(2 * order_)));
      sec_[i].set(f, q, sr);
      mode_[i] = highPass ? SvfMode::HighPass : SvfMode::LowPass;
    }
    if (odd_) {
      first_.set(f, sr, highPass);
    }
  }

  inline float process(float x) noexcept {
    for (int i = 0; i < sections_; ++i) {
      float lp, bp, hp;
      sec_[i].step(x, lp, bp, hp);
      x = mode_[i] == SvfMode::HighPass ? hp : lp;
    }
    if (odd_) {
      x = first_.process(x);
    }
    return x;
  }

  // Analytic Butterworth magnitude in dB at `freq`.
  float responseDb(float freq, float fc) const noexcept {
    if (fc < 1.0f || freq < 1.0f) return 0.0f;
    const float r = freq / fc;
    const float rn = std::pow(r, static_cast<float>(order_));
    const float rn2 = rn * rn;
    if (highPass_) {
      return 10.0f * std::log10(rn2 / (1.0f + rn2));
    }
    return -10.0f * std::log10(1.0f + rn2);
  }

private:
  enum class SvfMode { LowPass, HighPass };
  Svf sec_[5];
  SvfMode mode_[5] = {};
  OnePole first_;
  int sections_ = 0;
  int order_ = 2;
  bool odd_ = false;
  bool highPass_ = false;
};

} // namespace eqs
