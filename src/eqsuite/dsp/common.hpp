// EQ Suite — common.hpp
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Thin compatibility layer over hearth-dsp.  The shared DSP lives in
// <hdsp/...>; these aliases keep the model code and tests in namespace eqs.
#pragma once

#include <hdsp/adaa.hpp>
#include <hdsp/biquad.hpp>
#include <hdsp/db.hpp>
#include <hdsp/oversample.hpp>
#include <hdsp/smoother.hpp>
#include <hdsp/util.hpp>

namespace eqs {

using hdsp::Adaa;
using hdsp::AsymShaper;
using hdsp::Biquad;
using hdsp::kPi;
using hdsp::Oversampler;
using hdsp::clampf;
using hdsp::dbToGain;
using hdsp::gainToDb;
using hdsp::logCosh;

} // namespace eqs
