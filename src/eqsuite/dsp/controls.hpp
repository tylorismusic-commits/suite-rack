// EQ Suite — controls.hpp
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cstddef>

namespace eqs {

// Model selector, in the order shown on the faceplate tabs.
enum class Model : int {
  Api560 = 0,        // 10-band graphic, proportional Q, 2520 output stage
  PultecEqp1a = 1,   // passive boost/cut with transformer colour
  Ssl4000G = 2,      // 4-band G-series console EQ with HPF/LPF
  Neve1073 = 3,      // 3-band inductor EQ, HPF, optional input transformer
  MaagEq4 = 4,       // 5 fixed bands + AIR BAND high shelf
  Neve88r = 5,       // 4-band 88RS-style parametric with HPF/LPF
  Api550a = 6,       // 3-band stepped proportional-Q EQ
  MassivePassive = 7,// 4-band parallel passive EQ, bell/shelf, HPF/LPF
  Count = 8
};

inline constexpr const char* kModelShortNames[] = {
    "GRAPHIC", "PASSIVE", "CONSOLE", "3-BAND", "AIR", "4-BAND", "STEPPED", "PARALLEL"};

// Raw parameter values mirroring Shared::get().  Every model reads the slots
// it owns through mapping.hpp; inactive models' slots are ignored.
struct Controls {
  int model = 0;
  bool enabled = true;
  float output = 0.5f;
  float mix = 1.0f;
  float oversample = 2.0f;

  // API 560
  float g560[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

  // Pultec EQP-1A
  float pultecLowBoost = 0.0f;
  float pultecLowCut = 0.0f;
  float pultecLowFreq = 2.0f;
  float pultecHighBoost = 0.0f;
  float pultecHighCut = 0.0f;
  float pultecHighFreq = 3.0f;
  float pultecHighCutFreq = 2.0f;
  float pultecBandwidth = 0.35f;

  // SSL 4000 G
  float sslLfFreq = 0.40f;
  float sslLfGain = 0.5f;
  float sslLfBell = 0.0f;
  float sslLmfFreq = 0.35f;
  float sslLmfGain = 0.5f;
  float sslLmfQ = 0.5f;
  float sslLmfDiv3 = 0.0f;
  float sslHmfFreq = 0.40f;
  float sslHmfGain = 0.5f;
  float sslHmfQ = 0.5f;
  float sslHmfMul3 = 0.0f;
  float sslHfFreq = 0.5f;
  float sslHfGain = 0.5f;
  float sslHfBell = 0.0f;
  float sslHpf = 0.0f;
  float sslLpf = 0.0f;

  // Neve 1073
  float n1073Hpf = 0.0f;
  float n1073LowFreq = 2.0f;
  float n1073LowGain = 0.5f;
  float n1073MidFreq = 2.0f;
  float n1073MidGain = 0.5f;
  float n1073HighGain = 0.5f;
  float n1073Xfmr = 0.0f;
  float n1073Drive = 0.35f;

  // Maag EQ4
  float maagSub = 0.5f;
  float maag40 = 0.5f;
  float maag160 = 0.5f;
  float maag650 = 0.5f;
  float maag2500 = 0.5f;
  float maagAirGain = 0.0f;
  float maagAirFreq = 0.0f;

  // Neve 88R
  float n88rHpf = 0.0f;
  float n88rLpf = 0.0f;
  float n88rLfFreq = 0.5f;
  float n88rLfGain = 0.5f;
  float n88rLfShelf = 0.0f;
  float n88rLfHiQ = 0.0f;
  float n88rLmfFreq = 0.5f;
  float n88rLmfGain = 0.5f;
  float n88rLmfQ = 0.5f;
  float n88rHmfFreq = 0.5f;
  float n88rHmfGain = 0.5f;
  float n88rHmfQ = 0.5f;
  float n88rHfFreq = 0.5f;
  float n88rHfGain = 0.5f;
  float n88rHfShelf = 0.0f;
  float n88rHfHiQ = 0.0f;

  // API 550A
  float api550aLfFreq = 3.0f;
  float api550aLfGain = 5.0f;
  float api550aLfShelf = 1.0f;
  float api550aMfFreq = 2.0f;
  float api550aMfGain = 5.0f;
  float api550aHfFreq = 3.0f;
  float api550aHfGain = 5.0f;
  float api550aHfShelf = 1.0f;
  float api550aBp = 0.0f;

  // Manley Massive Passive
  float mppMode[4] = {0, 0, 0, 0};
  float mppFreq[4] = {4, 5, 6, 7};
  float mppGain[4] = {0, 0, 0, 0};
  float mppShelf[4] = {0, 0, 0, 0};
  float mppBw[4] = {0.5f, 0.5f, 0.5f, 0.5f};
  float mppHpf = 0.0f;
  float mppLpf = 5.0f;
};

struct Meters {
  float inPeakLDb = -120.0f;
  float inPeakRDb = -120.0f;
  float outPeakLDb = -120.0f;
  float outPeakRDb = -120.0f;
  float outPeakDb = -120.0f;
};

} // namespace eqs
