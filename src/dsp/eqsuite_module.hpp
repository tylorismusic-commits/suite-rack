// Suite Rack — EQ Suite model adapter and per-slot wrapper
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The eight EQ Suite equalisers are vendored from the EQ Suite repository
// (src/eqsuite/dsp) so Suite Rack carries the same hardware-accurate models,
// including the wave-digital-filter Passive Program network.  Slot controls
// are the compact twelve-control 500-series subset exposed by the rack.
#pragma once

#include <algorithm>
#include <cmath>

#include "eqsuite/dsp/controls.hpp"
#include "eqsuite/dsp/mapping.hpp"
#include "eqsuite/dsp/models/api550a.hpp"
#include "eqsuite/dsp/models/api560.hpp"
#include "eqsuite/dsp/models/maag_eq4.hpp"
#include "eqsuite/dsp/models/massive_passive.hpp"
#include "eqsuite/dsp/models/neve1073.hpp"
#include "eqsuite/dsp/models/neve88r.hpp"
#include "eqsuite/dsp/models/pultec_eqp1a.hpp"
#include "eqsuite/dsp/models/ssl4000g.hpp"
#include "controls.hpp"
#include "module_ids.hpp"

namespace rack {

inline bool moduleIsEqSuite(int id) noexcept {
  switch (static_cast<ModuleId>(id)) {
    case ModuleId::Pultec:
    case ModuleId::EqGraphic10:
    case ModuleId::EqConsoleG:
    case ModuleId::EqClassic3Band:
    case ModuleId::EqAirEq:
    case ModuleId::EqConsole4Band:
    case ModuleId::EqStepped3Band:
    case ModuleId::EqParallelPassive:
      return true;
    default:
      return false;
  }
}

inline int eqSuiteModelFor(int type) noexcept {
  switch (static_cast<ModuleId>(type)) {
    case ModuleId::EqGraphic10: return 0;
    case ModuleId::Pultec: return 1;
    case ModuleId::EqConsoleG: return 2;
    case ModuleId::EqClassic3Band: return 3;
    case ModuleId::EqAirEq: return 4;
    case ModuleId::EqConsole4Band: return 5;
    case ModuleId::EqStepped3Band: return 6;
    case ModuleId::EqParallelPassive: return 7;
    default: return -1;
  }
}

inline float eqSnapStep(float v, int count) noexcept {
  const int last = std::max(count - 1, 1);
  return static_cast<float>(std::clamp(
      static_cast<int>(std::lround(std::clamp(v, 0.0f, 1.0f) * last)), 0,
      last));
}

inline eqs::Controls eqSuiteControlsFrom(const SlotControls& c) noexcept {
  eqs::Controls out;
  const int model = eqSuiteModelFor(c.type);
  out.model = std::max(model, 0);
  switch (static_cast<ModuleId>(c.type)) {
    case ModuleId::EqGraphic10:
      for (int i = 0; i < 10; ++i) {
        out.g560[i] =
            -12.0f + std::round(std::clamp(c.c[i], 0.0f, 1.0f) * 12.0f) * 2.0f;
      }
      break;
    case ModuleId::Pultec:
      out.pultecLowBoost = c.c[0] * 10.0f;
      out.pultecLowFreq = eqSnapStep(c.c[1], 4);
      out.pultecLowCut = c.c[2] * 10.0f;
      out.pultecHighBoost = c.c[3] * 10.0f;
      out.pultecHighFreq = eqSnapStep(c.c[4], 7);
      out.pultecHighCut = c.c[5] * 10.0f;
      out.pultecHighCutFreq = eqSnapStep(c.c[6], 3);
      out.pultecBandwidth = std::clamp(c.c[7], 0.0f, 1.0f);
      break;
    case ModuleId::EqConsoleG:
      out.sslLfFreq = c.c[0];
      out.sslLfGain = c.c[1];
      out.sslLmfFreq = c.c[2];
      out.sslLmfGain = c.c[3];
      out.sslLmfQ = c.c[4];
      out.sslHmfFreq = c.c[5];
      out.sslHmfGain = c.c[6];
      out.sslHmfQ = c.c[7];
      out.sslHfFreq = c.c[8];
      out.sslHfGain = c.c[9];
      out.sslHpf = c.c[10];
      out.sslLpf = c.c[11];
      break;
    case ModuleId::EqClassic3Band:
      out.n1073Hpf = eqSnapStep(c.c[0], 5);
      out.n1073LowFreq = eqSnapStep(c.c[1], 4);
      out.n1073LowGain = c.c[2];
      out.n1073MidFreq = eqSnapStep(c.c[3], 6);
      out.n1073MidGain = c.c[4];
      out.n1073HighGain = c.c[5];
      out.n1073Xfmr = c.c[6] > 0.5f ? 1.0f : 0.0f;
      out.n1073Drive = c.c[7];
      break;
    case ModuleId::EqAirEq:
      out.maagSub = c.c[0];
      out.maag40 = c.c[1];
      out.maag160 = c.c[2];
      out.maag650 = c.c[3];
      out.maag2500 = c.c[4];
      out.maagAirGain = c.c[5];
      out.maagAirFreq = eqSnapStep(c.c[6], 6);
      break;
    case ModuleId::EqConsole4Band:
      out.n88rLfFreq = c.c[0];
      out.n88rLfGain = c.c[1];
      out.n88rLmfFreq = c.c[2];
      out.n88rLmfGain = c.c[3];
      out.n88rLmfQ = c.c[4];
      out.n88rHmfFreq = c.c[5];
      out.n88rHmfGain = c.c[6];
      out.n88rHmfQ = c.c[7];
      out.n88rHfFreq = c.c[8];
      out.n88rHfGain = c.c[9];
      out.n88rHpf = c.c[10];
      out.n88rLpf = c.c[11];
      break;
    case ModuleId::EqStepped3Band:
      out.api550aLfFreq = eqSnapStep(c.c[0], 7);
      out.api550aLfGain = eqSnapStep(c.c[1], 11);
      out.api550aLfShelf = c.c[2] > 0.5f ? 1.0f : 0.0f;
      out.api550aMfFreq = eqSnapStep(c.c[3], 7);
      out.api550aMfGain = eqSnapStep(c.c[4], 11);
      out.api550aHfFreq = eqSnapStep(c.c[5], 7);
      out.api550aHfGain = eqSnapStep(c.c[6], 11);
      out.api550aHfShelf = c.c[7] > 0.5f ? 1.0f : 0.0f;
      out.api550aBp = c.c[8] > 0.5f ? 1.0f : 0.0f;
      break;
    case ModuleId::EqParallelPassive:
      for (int b = 0; b < 4; ++b) {
        out.mppMode[b] = eqSnapStep(c.c[b * 3], 3);
        out.mppFreq[b] = eqSnapStep(c.c[b * 3 + 1], 11);
        out.mppGain[b] = c.c[b * 3 + 2];
        out.mppShelf[b] = 0.0f;
        out.mppBw[b] = 0.5f;
      }
      out.mppHpf = 0.0f;
      out.mppLpf = 5.0f;
      break;
    default:
      break;
  }
  return out;
}

class EqSuiteModule {
public:
  void prepare(float sampleRate) noexcept {
    sr_ = sampleRate > 0.0f ? sampleRate : 48000.0f;
    api560_.prepare(sr_);
    pultec_.prepare(sr_);
    ssl_.prepare(sr_);
    n1073_.prepare(sr_);
    maag_.prepare(sr_);
    n88r_.prepare(sr_);
    api550a_.prepare(sr_);
    mpp_.prepare(sr_);
    model_ = 1;
  }

  void reset() noexcept {
    api560_.reset();
    pultec_.reset();
    ssl_.reset();
    n1073_.reset();
    maag_.reset();
    n88r_.reset();
    api550a_.reset();
    mpp_.reset();
  }

  void setControls(const SlotControls& c) noexcept {
    const int model = eqSuiteModelFor(c.type);
    model_ = model;
    if (model < 0) return;
    ctl_ = eqSuiteControlsFrom(c);
    switch (model) {
      case 0: api560_.setControls(ctl_); break;
      case 1: pultec_.setControls(ctl_); break;
      case 2: ssl_.setControls(ctl_); break;
      case 3: n1073_.setControls(ctl_); break;
      case 4: maag_.setControls(ctl_); break;
      case 5: n88r_.setControls(ctl_); break;
      case 6: api550a_.setControls(ctl_); break;
      case 7: mpp_.setControls(ctl_); break;
      default: break;
    }
  }

  inline void process(float& l, float& r) noexcept {
    switch (model_) {
      case 0: api560_.process(l, r); break;
      case 1: pultec_.process(l, r); break;
      case 2: ssl_.process(l, r); break;
      case 3: n1073_.process(l, r); break;
      case 4: maag_.process(l, r); break;
      case 5: n88r_.process(l, r); break;
      case 6: api550a_.process(l, r); break;
      case 7: mpp_.process(l, r); break;
      default: break;
    }
  }

  int latencySamples() const noexcept { return 0; }

private:
  float sr_ = 48000.0f;
  int model_ = 1;
  eqs::Controls ctl_;
  eqs::Api560Model api560_;
  eqs::PultecEqp1aModel pultec_;
  eqs::Ssl4000GModel ssl_;
  eqs::Neve1073Model n1073_;
  eqs::MaagEq4Model maag_;
  eqs::Neve88rModel n88r_;
  eqs::Api550aModel api550a_;
  eqs::MassivePassiveModel mpp_;
};

} // namespace rack
