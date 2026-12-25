// EQ Suite — minimal wave-digital-filter primitives
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The passive equaliser model uses a wave-digital filter derived from the
// published passive EQ schematic.  These classes implement the small subset of
// WDF scattering elements needed: resistor, capacitor, inductor, two-port
// series/parallel adaptors and an ideal voltage source.  The WDF formulation
// follows the standard wave-variable definition (voltage = (a+b)/2) and the
// trapezoidal equivalent impedances R_C = 1/(2 f_s C), R_L = 2 f_s L.
#pragma once

#include <cmath>
#include <cstddef>
#include <vector>

namespace eqs {

struct WdfNode {
  double R = 1.0e-9;
  double G = 1.0e9;
  double a = 0.0;
  double b = 0.0;
  WdfNode* parent = nullptr;

  virtual ~WdfNode() = default;
  void connectToParent(WdfNode* p) noexcept { parent = p; }
  virtual void calcImpedance() noexcept = 0;
  virtual void incident(double x) noexcept = 0;
  virtual double reflected() noexcept = 0;
  virtual void reset() noexcept {
    a = 0.0;
    b = 0.0;
  }
  void propagateImpedance() noexcept {
    calcImpedance();
    if (parent) parent->propagateImpedance();
  }
  double voltage() const noexcept { return 0.5 * (a + b); }
};

class WdfResistor final : public WdfNode {
public:
  explicit WdfResistor(double r = 1.0e-9) : r_(r) { calcImpedance(); }
  void setResistance(double r) noexcept {
    if (r == r_) return;
    r_ = r;
    propagateImpedance();
  }
  void calcImpedance() noexcept override {
    R = r_;
    G = 1.0 / r_;
  }
  void incident(double x) noexcept override { a = x; }
  double reflected() noexcept override {
    b = 0.0;
    return b;
  }

private:
  double r_;
};

class WdfCapacitor final : public WdfNode {
public:
  WdfCapacitor(double c, double fs) : c_(c), fs_(fs) { calcImpedance(); }
  void prepare(double fs) noexcept {
    fs_ = fs > 0.0 ? fs : 48000.0;
    propagateImpedance();
    reset();
  }
  void setCapacitance(double c) noexcept {
    if (c == c_) return;
    c_ = c;
    propagateImpedance();
  }
  void calcImpedance() noexcept override {
    R = 1.0 / (2.0 * c_ * fs_);
    G = 1.0 / R;
  }
  void incident(double x) noexcept override {
    a = x;
    z_ = x;
  }
  double reflected() noexcept override {
    b = z_;
    return b;
  }
  void reset() noexcept override {
    WdfNode::reset();
    z_ = 0.0;
  }
  double state() const noexcept { return z_; }
  void setState(double z) noexcept { z_ = z; }

private:
  double c_;
  double fs_;
  double z_ = 0.0;
};

class WdfInductor final : public WdfNode {
public:
  WdfInductor(double l, double fs) : l_(l), fs_(fs) { calcImpedance(); }
  void prepare(double fs) noexcept {
    fs_ = fs > 0.0 ? fs : 48000.0;
    propagateImpedance();
    reset();
  }
  void setInductance(double l) noexcept {
    if (l == l_) return;
    l_ = l;
    propagateImpedance();
  }
  void calcImpedance() noexcept override {
    R = 2.0 * l_ * fs_;
    G = 1.0 / R;
  }
  void incident(double x) noexcept override {
    a = x;
    z_ = x;
  }
  double reflected() noexcept override {
    b = -z_;
    return b;
  }
  void reset() noexcept override {
    WdfNode::reset();
    z_ = 0.0;
  }
  double state() const noexcept { return z_; }
  void setState(double z) noexcept { z_ = z; }

private:
  double l_;
  double fs_;
  double z_ = 0.0;
};

class WdfSeries final : public WdfNode {
public:
  WdfSeries(WdfNode& p1, WdfNode& p2) : p1_(p1), p2_(p2) {
    p1_.connectToParent(this);
    p2_.connectToParent(this);
    calcImpedance();
  }
  void calcImpedance() noexcept override {
    R = p1_.R + p2_.R;
    G = 1.0 / R;
    reflect_ = p1_.R / R;
  }
  void incident(double x) noexcept override {
    const double b1 = p1_.b - reflect_ * (x + p1_.b + p2_.b);
    p1_.incident(b1);
    p2_.incident(-(x + b1));
    a = x;
  }
  double reflected() noexcept override {
    b = -(p1_.reflected() + p2_.reflected());
    return b;
  }
  void reset() noexcept override {
    WdfNode::reset();
  }

private:
  WdfNode& p1_;
  WdfNode& p2_;
  double reflect_ = 1.0;
};

class WdfParallel final : public WdfNode {
public:
  WdfParallel(WdfNode& p1, WdfNode& p2) : p1_(p1), p2_(p2) {
    p1_.connectToParent(this);
    p2_.connectToParent(this);
    calcImpedance();
  }
  void calcImpedance() noexcept override {
    G = p1_.G + p2_.G;
    R = 1.0 / G;
    reflect_ = p1_.G / G;
  }
  void incident(double x) noexcept override {
    const double b2 = b - p2_.b + x;
    p1_.incident(b2 + bDiff_);
    p2_.incident(b2);
    a = x;
  }
  double reflected() noexcept override {
    p1_.reflected();
    p2_.reflected();
    bDiff_ = p2_.b - p1_.b;
    b = p2_.b - reflect_ * bDiff_;
    return b;
  }
  void reset() noexcept override {
    WdfNode::reset();
    bDiff_ = 0.0;
  }

private:
  WdfNode& p1_;
  WdfNode& p2_;
  double reflect_ = 1.0;
  double bDiff_ = 0.0;
};

class WdfVoltageSource final : public WdfNode {
public:
  explicit WdfVoltageSource(WdfNode& next) : next_(next) {
    next_.connectToParent(this);
  }
  void setVoltage(double v) noexcept { vs_ = v; }
  void calcImpedance() noexcept override {}
  void incident(double x) noexcept override { a = x; }
  double reflected() noexcept override {
    b = -a + 2.0 * vs_;
    return b;
  }

private:
  WdfNode& next_;
  double vs_ = 0.0;
};

} // namespace eqs
