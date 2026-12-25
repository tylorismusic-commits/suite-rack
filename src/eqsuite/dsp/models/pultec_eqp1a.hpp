// EQ Suite — Passive Program Equaliser model
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The low/high boost/attenuate network is a wave-digital-filter port of the
// published passive equaliser schematic.  Unlike two generic shelves, the
// boost and cut resistors share one ganged frequency switch and a passive
// network: the attenuation shelf turns over above the boost shelf, so
// simultaneous boost and cut leaves a low lift with a resonant dip above it
// instead of cancelling.  Component values follow the published schematic and
// the simulation reference curves (LTSpice/pywdf comparison):
//   low boost/cut selector caps 2.2u/1.1u/560n/330n (C2, C1=C2/30);
//   high boost LC tank RATIO_L1_C1 = 12e6; high cut caps 270n/135n/68n;
//   pot maxima 8.2k (low boost), 110k (low cut), 12k (high boost),
//   1k (high cut), Q network 390 ohm + 0..3.9k.
// A light transformer-flavoured asymmetric soft stage follows the passive
// network for the unit's iron colour.
#pragma once

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstring>

#include "dsp/controls.hpp"
#include "dsp/filters.hpp"
#include "dsp/mapping.hpp"
#include "dsp/wdf.hpp"

namespace eqs {

namespace pultec_detail {

inline double loCapC2(int freqIdx) {
  switch (std::clamp(freqIdx, 0, 3)) {
    case 0: return 2.2e-6;   // 20 Hz
    case 1: return 1.1e-6;   // 30 Hz
    case 2: return 560e-9;   // 60 Hz
    default: return 330e-9;  // 100 Hz
  }
}

inline double hiCutCap(int freqIdx) {
  switch (std::clamp(freqIdx, 0, 2)) {
    case 0: return 270e-9;   // 5 kHz
    case 1: return 135e-9;   // 10 kHz
    default: return 68e-9;   // 20 kHz
  }
}

inline void hiBoostLC(int freqIdx, double* c, double* l) {
  static constexpr double kFreq[7] = {3000.0, 4000.0, 5000.0, 8000.0,
                                      10000.0, 12000.0, 16000.0};
  const double fc = kFreq[std::clamp(freqIdx, 0, 6)];
  const double ratio = 12.0e6;
  const double w = 2.0 * 3.14159265358979323846 * fc;
  const double cval = std::sqrt(1.0 / (ratio * w * w));
  *c = cval;
  *l = ratio * cval;
}

// Concrete passive network, identical topology to the published schematic
// reference model.  Two channels are instantiated by the stereo model.
class PassiveNetwork {
public:
  explicit PassiveNetwork(double fs = 192000.0)
      : c1_(hiBoostLCDefaultC(), 48000.0),
        l1_(hiBoostLCDefaultL(), 48000.0),
        chicut_(68e-9, 48000.0),
        loc1_(loCapDefault() / 30.0, 48000.0),
        loc2_(loCapDefault(), 48000.0),
        srq_(rq_, rqOffset_),
        sclc_(c1_, l1_),
        c_(sclc_, srq_),
        pcd_(c_, rBoostHi2_),
        g_(chicut_, r1_),
        pfg_(rCutHi2_, g_),
        sefg_(rCutHi1_, pfg_),
        h_(loc1_, rCutLo_),
        i_(r2_, r3_),
        shi_(h_, i_),
        pefghi_(sefg_, shi_),
        j_(rBoostLo_, loc2_),
        s1_(rBoostHi1_, pcd_),
        s2_(s1_, pefghi_),
        s3_(s2_, j_),
        vin_(s3_) {
    prepare(fs);
    setParameters(0.0f, 0.0f, 0.0f, 0.0f, 0.35f, 2, 3, 2);
    reset();
  }

  void prepare(double fs) {
    fs_ = fs > 0.0 ? fs : 192000.0;
    c1_.prepare(fs_);
    l1_.prepare(fs_);
    chicut_.prepare(fs_);
    loc1_.prepare(fs_);
    loc2_.prepare(fs_);
    reset();
  }

  void reset() noexcept {
    c1_.reset();
    l1_.reset();
    chicut_.reset();
    loc1_.reset();
    loc2_.reset();
    srq_.reset();
    sclc_.reset();
    c_.reset();
    pcd_.reset();
    rHint_.reset();
    g_.reset();
    pfg_.reset();
    sefg_.reset();
    h_.reset();
    i_.reset();
    shi_.reset();
    pefghi_.reset();
    j_.reset();
    s1_.reset();
    s2_.reset();
    s3_.reset();
    vin_.reset();
  }

  // Knob values are 0..10 as printed on the panel; the passive network uses
  // normalised 0..1 resistance.  The trims keep the maximum boost/cut in the
  // published range (~13.5 dB low boost, ~17.5 dB low cut, ~18 dB high boost,
  // ~16 dB high cut) while preserving the taper of the original pots.
  void setParameters(float loBoostKnob, float loCutKnob, float hiBoostKnob,
                     float hiCutKnob, float bandwidth, int loFreqIdx,
                     int hiBoostIdx, int hiCutIdx) {
    const double loBoost = std::clamp(loBoostKnob / 10.0, 0.0, 1.0) * 0.57;
    const double loCut = std::clamp(loCutKnob / 10.0, 0.0, 1.0) * 0.71;
    const double hiBoost = std::clamp(hiBoostKnob / 10.0, 0.0, 1.0) * 0.965;
    const double hiCut = std::clamp(hiCutKnob / 10.0, 0.0, 1.0) * 0.99;
    const double bw = clamp01(bandwidth);
    const int lf = std::clamp(loFreqIdx, 0, 3);
    const int hf = std::clamp(hiBoostIdx, 0, 6);
    const int cf = std::clamp(hiCutIdx, 0, 2);

    rBoostLo_.setResistance(std::max(loBoost, 1.0e-6) * 8.2e3);
    rCutLo_.setResistance(std::max(loCut, 1.0e-6) * 110.0e3);
    rBoostHi1_.setResistance((1.0 - hiBoost) * 12.0e3);
    rBoostHi2_.setResistance(std::max(hiBoost, 1.0e-6) * 12.0e3);
    rCutHi1_.setResistance((1.0 - hiCut) * 1.0e3);
    rCutHi2_.setResistance(std::max(hiCut, 1.0e-6) * 1.0e3);
    rq_.setResistance(std::max(bw * 3900.0, 1.0e-3));

    const double c2 = loCapC2(lf);
    loc2_.setCapacitance(c2);
    loc1_.setCapacitance(c2 / 30.0);
    chicut_.setCapacitance(hiCutCap(cf));
    double hc = 0.0, hl = 0.0;
    hiBoostLC(hf, &hc, &hl);
    c1_.setCapacitance(hc);
    l1_.setInductance(hl);
  }

  inline double process(double x) noexcept {
    vin_.setVoltage(x);
    vin_.incident(s3_.reflected());
    s3_.incident(vin_.reflected());
    return (-j_.voltage() + r3_.voltage()) * 15.4882;
  }

  // States in a fixed order used by the frequency-response matrix builder.
  void getStates(double* s) const noexcept {
    s[0] = c1_.state();
    s[1] = chicut_.state();
    s[2] = loc1_.state();
    s[3] = loc2_.state();
    s[4] = l1_.state();
  }
  void setStates(const double* s) noexcept {
    c1_.setState(s[0]);
    chicut_.setState(s[1]);
    loc1_.setState(s[2]);
    loc2_.setState(s[3]);
    l1_.setState(s[4]);
  }

private:
  static double loCapDefault() noexcept { return 560e-9; }
  static double hiBoostLCDefaultC() noexcept {
    double c = 0.0, l = 0.0;
    hiBoostLC(3, &c, &l);
    return c;
  }
  static double hiBoostLCDefaultL() noexcept {
    double c = 0.0, l = 0.0;
    hiBoostLC(3, &c, &l);
    return l;
  }

  double fs_ = 192000.0;
  // Leaves first; adaptors reference them.
  WdfResistor rBoostHi1_{12.0e3};
  WdfResistor rBoostHi2_{1.0e-6 * 12.0e3};
  WdfResistor rCutHi1_{1.0e3};
  WdfResistor rCutHi2_{1.0e-6 * 1.0e3};
  WdfResistor rq_{0.35 * 3900.0};
  WdfResistor rqOffset_{390.0};
  WdfResistor rCutLo_{1.0e-6 * 110.0e3};
  WdfResistor rBoostLo_{1.0e-6 * 8.2e3};
  WdfResistor r1_{91.0};
  WdfResistor r2_{1000.0};
  WdfResistor r3_{10000.0};
  WdfCapacitor c1_;
  WdfInductor l1_;
  WdfCapacitor chicut_;
  WdfCapacitor loc1_;
  WdfCapacitor loc2_;

  WdfSeries srq_;
  WdfSeries sclc_;
  WdfSeries c_;
  WdfParallel pcd_;
  WdfSeries g_;
  WdfParallel pfg_;
  WdfSeries sefg_;
  WdfParallel h_;
  WdfSeries i_;
  WdfSeries shi_;
  WdfParallel pefghi_;
  WdfParallel j_;
  WdfSeries s1_;
  WdfSeries s2_;
  WdfSeries s3_;
  // Extra adapter used only to keep reset() simple; no extra node in tree.
  struct DummyReset { void reset() noexcept {} } rHint_;
  WdfVoltageSource vin_;
};

// ---------------------------------------------------------------------------
// Frequency response of the same WDF network via its 5-state linear system.
// The matrices are cached per control configuration; solving a 5x5 system
// per frequency is cheap enough for the editor's live curve.
// ---------------------------------------------------------------------------
struct MatrixCache {
  bool valid = false;
  int loFreq = -1, hiBoost = -1, hiCut = -1;
  float loBoost = -1, loCut = -1, hiBoostGain = -1, hiCutGain = -1, bw = -1;
  double fs = 0.0;
  double A[5][5] = {};
  double B[5] = {};
  double C[5] = {};
  double D = 0.0;
};

inline void buildMatrices(MatrixCache& m, float loBoostKnob, float loCutKnob,
                          float hiBoostKnob, float hiCutKnob, float bw,
                          int loFreq, int hiBoost, int hiCut, double fs) {
  PassiveNetwork net(fs);
  net.setParameters(loBoostKnob, loCutKnob, hiBoostKnob, hiCutKnob, bw,
                    loFreq, hiBoost, hiCut);
  net.reset();
  const double zero[5] = {};
  for (int j = 0; j < 5; ++j) {
    double st[5] = {};
    st[j] = 1.0;
    net.setStates(st);
    const double y = net.process(0.0);
    double next[5];
    net.getStates(next);
    for (int i = 0; i < 5; ++i) m.A[i][j] = next[i];
    m.C[j] = y;
  }
  net.setStates(zero);
  const double y1 = net.process(1.0);
  double next1[5];
  net.getStates(next1);
  for (int i = 0; i < 5; ++i) m.B[i] = next1[i];
  m.D = y1;
}

inline std::complex<double> transfer(const MatrixCache& m, double freq,
                                     double fs) {
  using cd = std::complex<double>;
  cd M[5][5];
  cd rhs[5];
  const double omega = 2.0 * 3.14159265358979323846 * freq / fs;
  const cd z(std::cos(omega), std::sin(omega));
  for (int i = 0; i < 5; ++i) {
    for (int j = 0; j < 5; ++j) M[i][j] = (i == j ? z : cd(0.0, 0.0)) - m.A[i][j];
    rhs[i] = m.B[i];
  }
  for (int col = 0; col < 5; ++col) {
    int pivot = col;
    for (int r = col + 1; r < 5; ++r) {
      if (std::abs(M[r][col]) > std::abs(M[pivot][col])) pivot = r;
    }
    if (std::abs(M[pivot][col]) < 1.0e-15) return {};
    if (pivot != col) {
      for (int c = col; c < 5; ++c) std::swap(M[col][c], M[pivot][c]);
      std::swap(rhs[col], rhs[pivot]);
    }
    const cd diag = M[col][col];
    for (int c = col; c < 5; ++c) M[col][c] /= diag;
    rhs[col] /= diag;
    for (int r = 0; r < 5; ++r) {
      if (r == col) continue;
      const cd factor = M[r][col];
      if (factor == cd(0.0, 0.0)) continue;
      for (int c = col; c < 5; ++c) M[r][c] -= factor * M[col][c];
      rhs[r] -= factor * rhs[col];
    }
  }
  cd y = m.D;
  for (int i = 0; i < 5; ++i) y += m.C[i] * rhs[i];
  return y;
}

} // namespace pultec_detail

class PultecEqp1aModel {
public:
  void prepare(float sr) noexcept {
    sr_ = sr > 0.0f ? sr : 48000.0f;
    net_[0].prepare(sr_);
    net_[1].prepare(sr_);
    xfmrL_.reset();
    xfmrR_.reset();
  }

  void reset() noexcept {
    net_[0].reset();
    net_[1].reset();
    xfmrL_.reset();
    xfmrR_.reset();
  }

  void setControls(const Controls& c) noexcept {
    const int lf = std::clamp(static_cast<int>(std::lround(c.pultecLowFreq)), 0, 3);
    const int hf = std::clamp(static_cast<int>(std::lround(c.pultecHighFreq)), 0, 6);
    const int cf = std::clamp(static_cast<int>(std::lround(c.pultecHighCutFreq)), 0, 2);
    for (int ch = 0; ch < 2; ++ch) {
      net_[ch].setParameters(c.pultecLowBoost, c.pultecLowCut,
                             c.pultecHighBoost, c.pultecHighCut,
                             c.pultecBandwidth, lf, hf, cf);
    }
  }

  inline void process(float& l, float& r) noexcept {
    l = static_cast<float>(net_[0].process(l));
    r = static_cast<float>(net_[1].process(r));
    // Transformer / tube make-up stage colour: gentle asymmetric saturation.
    l = xfmrL_.process(l, 0.22f, 0.06f);
    r = xfmrR_.process(r, 0.22f, 0.06f);
  }

  int latencySamples() const noexcept { return 0; }

  static float responseDb(const Controls& c, float freq,
                          float sampleRate = 48000.0f) noexcept {
    const int mode = std::clamp(static_cast<int>(std::lround(c.oversample)), 0, 2);
    const double factor = mode == 0 ? 1.0 : (mode == 1 ? 2.0 : 4.0);
    const double fs = static_cast<double>(sampleRate) * factor;
    const int lf = std::clamp(static_cast<int>(std::lround(c.pultecLowFreq)), 0, 3);
    const int hf = std::clamp(static_cast<int>(std::lround(c.pultecHighFreq)), 0, 6);
    const int cf = std::clamp(static_cast<int>(std::lround(c.pultecHighCutFreq)), 0, 2);
    thread_local pultec_detail::MatrixCache cache;
    if (!cache.valid || cache.fs != fs || cache.loFreq != lf ||
        cache.hiBoost != hf || cache.hiCut != cf ||
        cache.loBoost != c.pultecLowBoost || cache.loCut != c.pultecLowCut ||
        cache.hiBoostGain != c.pultecHighBoost || cache.hiCutGain != c.pultecHighCut ||
        cache.bw != c.pultecBandwidth) {
      cache.valid = true;
      cache.fs = fs;
      cache.loFreq = lf;
      cache.hiBoost = hf;
      cache.hiCut = cf;
      cache.loBoost = c.pultecLowBoost;
      cache.loCut = c.pultecLowCut;
      cache.hiBoostGain = c.pultecHighBoost;
      cache.hiCutGain = c.pultecHighCut;
      cache.bw = c.pultecBandwidth;
      pultec_detail::buildMatrices(cache, c.pultecLowBoost, c.pultecLowCut,
                                   c.pultecHighBoost, c.pultecHighCut,
                                   c.pultecBandwidth, lf, hf, cf, fs);
    }
    const auto h = pultec_detail::transfer(cache, freq, fs);
    return 20.0f * std::log10(std::max(static_cast<float>(std::abs(h)), 1.0e-7f));
  }

private:
  float sr_ = 48000.0f;
  pultec_detail::PassiveNetwork net_[2];
  AsymShaper xfmrL_, xfmrR_;
};

} // namespace eqs
