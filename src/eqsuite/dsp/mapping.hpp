// EQ Suite — parameter mapping tables
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Every model maps its host parameters through these functions.  The DSP,
// the analytic response curves and the editor all use the same mapping so a
// drawn curve always matches the audio path.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace eqs {

inline float clamp01(float v) noexcept {
  return std::min(std::max(v, 0.0f), 1.0f);
}

inline float lerp(float a, float b, float t) noexcept {
  return a + (b - a) * clamp01(t);
}

inline float expMap(float v, float lo, float hi) noexcept {
  return lo * std::pow(hi / lo, clamp01(v));
}

inline float dbGain(float db) noexcept {
  return std::pow(10.0f, db * 0.05f);
}

inline float gainDb(float g) noexcept {
  return 20.0f * std::log10(std::max(g, 1.0e-9f));
}

inline float outputTrimDb(float raw) noexcept {
  return (clamp01(raw) - 0.5f) * 24.0f; // -12 .. +12 dB
}

// --- API 560 ---------------------------------------------------------------
inline constexpr float k560Freq[10] = {31.0f,  63.0f,  125.0f, 250.0f,  500.0f,
                                       1000.0f, 2000.0f, 4000.0f, 8000.0f,
                                       16000.0f};
// Published 560 filters are one octave wide, with proportional Q narrowing
// as the slider moves away from 0 dB.  The base and full-travel Q values per
// centre frequency are tabulated so the outer bands stay a little tighter.
inline constexpr float k560QBase[10] = {0.70f, 0.68f, 0.65f, 0.64f, 0.63f,
                                        0.63f, 0.64f, 0.66f, 0.69f, 0.74f};
inline constexpr float k560QFull[10] = {2.90f, 2.80f, 2.70f, 2.60f, 2.55f,
                                        2.50f, 2.60f, 2.65f, 2.75f, 2.95f};
inline float api560GainDb(float raw) noexcept {
  // Host parameter is the real dB value; the hardware moves in 2 dB detents
  // over the published +-12 dB range.
  const float snapped = std::round(std::clamp(raw, -12.0f, 12.0f) / 2.0f) * 2.0f;
  return snapped;
}
inline float api560Q(int band, float gainDb) noexcept {
  const int b = std::clamp(band, 0, 9);
  const float t = std::pow(std::min(std::fabs(gainDb) / 12.0f, 1.0f), 0.85f);
  return k560QBase[b] + (k560QFull[b] - k560QBase[b]) * t;
}

// --- Pultec EQP-1A ---------------------------------------------------------
inline constexpr float kPultecLowFreq[4] = {20.0f, 30.0f, 60.0f, 100.0f};
inline constexpr float kPultecHighFreq[7] = {3000.0f,  4000.0f,  5000.0f,
                                             8000.0f,  10000.0f, 12000.0f,
                                             16000.0f};
inline constexpr float kPultecHighCutFreq[3] = {5000.0f, 10000.0f, 20000.0f};
inline float pultecLowBoostDb(float raw) noexcept {
  return clamp01(raw / 10.0f) * 13.5f;
}
inline float pultecLowCutDb(float raw) noexcept {
  return clamp01(raw / 10.0f) * 17.5f;
}
inline float pultecHighCutDb(float raw) noexcept {
  return clamp01(raw / 10.0f) * 16.0f;
}
// Manual: the narrowest bandwidth delivers roughly 9 dB more boost than the
// broadest; the knob is 0 sharp .. 1 broad.
inline float pultecHighMaxDb(float bandwidth) noexcept {
  return 9.0f + 9.0f * (1.0f - clamp01(bandwidth));
}
inline float pultecHighBoostDb(float raw, float bandwidth) noexcept {
  return clamp01(raw / 10.0f) * pultecHighMaxDb(bandwidth);
}
inline float pultecHighQ(float bandwidth) noexcept {
  return 4.0f - 3.4f * clamp01(bandwidth); // sharp -> broad: Q 4 .. 0.6
}

// --- SSL 4000 G ------------------------------------------------------------
inline float sslLfFreq(float raw) noexcept { return expMap(raw, 30.0f, 450.0f); }
inline float sslLfGainDb(float raw) noexcept { return (clamp01(raw) * 2.0f - 1.0f) * 17.0f; }
inline float sslLmfFreqRaw(float raw) noexcept { return expMap(raw, 200.0f, 2500.0f); }
inline float sslLmfFreq(float raw, bool div3) noexcept {
  return sslLmfFreqRaw(raw) / (div3 ? 3.0f : 1.0f);
}
inline float sslHmfFreqRaw(float raw) noexcept { return expMap(raw, 600.0f, 7000.0f); }
inline float sslHmfFreq(float raw, bool mul3) noexcept {
  return sslHmfFreqRaw(raw) * (mul3 ? 3.0f : 1.0f);
}
inline float sslMidQ(float raw) noexcept { return 0.1f * std::pow(35.0f, clamp01(raw)); }
inline float sslMidGainDb(float raw, float qRaw) noexcept {
  const float scale = (15.0f + 5.0f * clamp01(qRaw)) / 20.0f;
  return (clamp01(raw) * 2.0f - 1.0f) * 20.0f * scale;
}
inline float sslHfFreq(float raw) noexcept { return expMap(raw, 1500.0f, 16000.0f); }
inline float sslHfGainDb(float raw) noexcept { return (clamp01(raw) * 2.0f - 1.0f) * 17.0f; }
inline float sslHpfFreq(float raw) noexcept {
  return raw < 0.002f ? 0.0f : expMap(raw, 16.0f, 350.0f);
}
inline float sslLpfFreq(float raw) noexcept {
  return raw < 0.002f ? 0.0f : expMap(raw, 3000.0f, 22000.0f);
}

// --- Neve 1073 -------------------------------------------------------------
inline constexpr float k1073Hpf[4] = {50.0f, 80.0f, 160.0f, 300.0f};
inline constexpr float k1073Low[4] = {35.0f, 60.0f, 110.0f, 220.0f};
inline constexpr float k1073Mid[6] = {360.0f, 700.0f, 1600.0f,
                                      3200.0f, 4800.0f, 7200.0f};
// Fixed-Q bell, growing slightly narrower as frequency rises, and narrowing
// with gain the way the inductor mid band does when pushed.
inline constexpr float k1073MidQ[6] = {0.72f, 0.88f, 1.05f,
                                       1.28f, 1.55f, 1.85f};
inline float n1073LowGainDb(float raw) noexcept { return (clamp01(raw) * 2.0f - 1.0f) * 16.0f; }
inline float n1073MidGainDb(float raw) noexcept { return (clamp01(raw) * 2.0f - 1.0f) * 18.0f; }
inline float n1073HighGainDb(float raw) noexcept { return (clamp01(raw) * 2.0f - 1.0f) * 16.0f; }
inline float n1073MidQFor(int freqIndex, float gainDb) noexcept {
  const float base = k1073MidQ[std::clamp(freqIndex, 0, 5)];
  const float push = std::min(std::fabs(gainDb) / 18.0f, 1.0f);
  return base * (1.0f + 0.18f * push);
}
inline float n1073XfmrDrive(float driveRaw) noexcept {
  return 0.35f + 2.65f * clamp01(driveRaw);
}

// --- Maag EQ4 --------------------------------------------------------------
// Published gain range per fixed band: +15 dB boost / -4.5 dB cut, centre at
// 0.5 on the host parameter.
inline float maagGainDb(float raw) noexcept {
  const float v = clamp01(raw);
  if (v < 0.5f) {
    return -((0.5f - v) / 0.5f) * 4.5f;
  }
  return ((v - 0.5f) / 0.5f) * 15.0f;
}
inline constexpr float kMaagAirFreq[5] = {2500.0f, 5000.0f, 10000.0f,
                                          20000.0f, 40000.0f};
inline float maagAirGainDb(float raw) noexcept { return clamp01(raw) * 20.0f; }
inline int maagAirIndex(float raw) noexcept {
  return std::clamp(static_cast<int>(std::lround(raw)), 0, 5);
}

// --- Neve 88R --------------------------------------------------------------
inline float n88rHpfFreq(float raw) noexcept {
  return raw < 0.002f ? 0.0f : expMap(raw, 30.0f, 300.0f);
}
inline float n88rLpfFreq(float raw) noexcept {
  return raw < 0.002f ? 0.0f : expMap(raw, 1500.0f, 18000.0f);
}
inline float n88rLfFreq(float raw) noexcept { return expMap(raw, 33.0f, 440.0f); }
inline float n88rHfFreq(float raw) noexcept { return expMap(raw, 1500.0f, 18000.0f); }
inline float n88rLmfFreq(float raw) noexcept { return expMap(raw, 120.0f, 2000.0f); }
inline float n88rHmfFreq(float raw) noexcept { return expMap(raw, 800.0f, 9000.0f); }
inline float n88rGainDb(float raw) noexcept { return (clamp01(raw) * 2.0f - 1.0f) * 20.0f; }
inline float n88rMidQ(float raw) noexcept { return expMap(raw, 0.3f, 7.0f); }
inline float n88rOuterQ(bool shelf, bool hiQ) noexcept {
  if (shelf) {
    return hiQ ? 1.35f : 0.70710678f; // resonant shelving vs standard shelf
  }
  return hiQ ? 1.8f : 0.7f; // 88RS bell low/high Q
}

// --- API 550A --------------------------------------------------------------
inline constexpr float k550aLf[7] = {30.0f, 40.0f, 50.0f, 100.0f,
                                     200.0f, 300.0f, 400.0f};
inline constexpr float k550aMf[7] = {200.0f, 400.0f, 600.0f, 800.0f,
                                     1500.0f, 3000.0f, 5000.0f};
inline constexpr float k550aHf[7] = {2500.0f, 5000.0f, 7000.0f, 10000.0f,
                                     12500.0f, 15000.0f, 20000.0f};
inline constexpr float k550aGain[11] = {-12.0f, -9.0f, -6.0f, -4.0f, -2.0f, 0.0f,
                                        2.0f,   4.0f,  6.0f,  9.0f,  12.0f};
inline int api550aStep(float raw) noexcept {
  return std::clamp(static_cast<int>(std::lround(raw)), 0, 10);
}
inline float api550aGainDb(float raw) noexcept { return k550aGain[api550aStep(raw)]; }
inline float api550aBellQ(int band, float gainDb) noexcept {
  // Proportional Q: the band starts broad at 2 dB and narrows toward 12 dB.
  static constexpr float kBase[3] = {0.55f, 0.65f, 0.55f};
  static constexpr float kFull[3] = {2.20f, 3.20f, 2.40f};
  const int b = std::clamp(band, 0, 2);
  const float t = std::pow(std::min(std::fabs(gainDb) / 12.0f, 1.0f), 0.9f);
  return kBase[b] + (kFull[b] - kBase[b]) * t;
}
inline float api550aShelfQ(float gainDb) noexcept {
  return 0.62f + 0.45f * std::min(std::fabs(gainDb) / 12.0f, 1.0f);
}
// The 2520 output stage is clean at low gain and adds asymmetrical
// saturation as the band gains climb.
inline float api550aSatDrive(float maxAbsGainDb) noexcept {
  return 0.22f + 1.9f * std::pow(std::min(maxAbsGainDb / 12.0f, 1.0f), 1.4f);
}

// --- Manley Massive Passive ------------------------------------------------
inline constexpr float kMppFreq[4][11] = {
    {22.0f, 33.0f, 47.0f, 68.0f, 100.0f, 150.0f, 220.0f, 330.0f, 470.0f,
     680.0f, 1000.0f},
    {82.0f, 120.0f, 180.0f, 270.0f, 390.0f, 560.0f, 820.0f, 1200.0f, 1800.0f,
     2700.0f, 3900.0f},
    {220.0f, 330.0f, 470.0f, 680.0f, 1000.0f, 1500.0f, 2200.0f, 3300.0f,
     4700.0f, 6800.0f, 10000.0f},
    {560.0f, 820.0f, 1200.0f, 1800.0f, 2700.0f, 3900.0f, 5600.0f, 8200.0f,
     12000.0f, 16000.0f, 27000.0f}};
inline constexpr float kMppHpf[5] = {22.0f, 39.0f, 68.0f, 120.0f, 220.0f};
inline constexpr float kMppLpf[5] = {6000.0f, 7500.0f, 9000.0f, 12000.0f,
                                     18000.0f};
inline int mppFreqIndex(int band, float raw) noexcept {
  (void)band;
  return std::clamp(static_cast<int>(std::lround(raw)), 0, 10);
}
inline float mppFreq(int band, float raw) noexcept {
  return kMppFreq[std::clamp(band, 0, 3)][mppFreqIndex(band, raw)];
}
inline int mppMode(float raw) noexcept {
  return std::clamp(static_cast<int>(std::lround(raw)), 0, 2);
}
inline float mppGainDb(float raw) noexcept { return clamp01(raw) * 20.0f; }
// Bell Q and the gain available at the selected bandwidth.  Wide settings
// deliver only a fraction of the 20 dB, matching the passive network.
inline float mppBellQ(float bw) noexcept {
  return 0.9f + 2.4f * std::pow(clamp01(bw), 0.8f);
}
inline float mppBellGainDb(float gainDb, float bw) noexcept {
  return gainDb * (0.30f + 0.70f * std::pow(clamp01(bw), 1.1f));
}
inline float mppShelfQ(float bw) noexcept {
  return 0.62f + 1.05f * clamp01(bw);
}
inline float mppShelfGainDb(float gainDb, float bw) noexcept {
  return gainDb * (1.0f - 0.40f * clamp01(bw));
}
inline float mppShelfDipDb(float gainDb, float bw) noexcept {
  return 0.32f * gainDb * clamp01(bw);
}
inline float mppHpfFreq(float raw) noexcept {
  const int i = std::clamp(static_cast<int>(std::lround(raw)), 0, 5);
  return i <= 0 ? 0.0f : kMppHpf[i - 1];
}
inline float mppLpfFreq(float raw) noexcept {
  const int i = std::clamp(static_cast<int>(std::lround(raw)), 0, 5);
  return i >= 5 ? 0.0f : kMppLpf[i];
}
inline int mppLpfSlopeOct(float raw) noexcept {
  const int i = std::clamp(static_cast<int>(std::lround(raw)), 0, 5);
  switch (i) {
    case 3: return 24;
    case 4: return 60;
    default: return 18;
  }
}

} // namespace eqs
