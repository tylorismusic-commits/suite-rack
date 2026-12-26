// Suite Rack — module registry
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Every browser entry is a compact 500-series module: one job, a handful of
// controls and no deep pages. The registry is the single place that maps a
// module id to its name, category, visible controls and DSP family.
#pragma once

#include <cstddef>

#include "module_ids.hpp"
#include "params.hpp"

namespace rack {

enum class ControlFormat {
  Percent,
  ThresholdDb,
  GainDb,
  Ratio,
  AttackMs,
  ReleaseMs,
  ScHpfHz,
  EqHpfHz,
  EqLpfHz,
  AirFreqHz,
  TiltDb,
  AirDb,
  GateThresholdDb,
  RangeDb,
  GateAttackMs,
  GateReleaseMs,
  HoldMs,
  BipolarPercent,
  ClipDriveDb,
  ClipCeilingDb,
  ClipMode,
  DeEssFreqHz,
  DeEssRangeDb,
  LimiterCeilingDb,
  LimiterReleaseMs,
  WidthPercent,
  MonoHz,
  CrushBits,
  CrushToneHz,
  FilterCutoffHz,
  LfoRateHz,
  FilterMode,
  MotionMode,
  SubFreqHz,
  DelayMs,
  DetuneMs,
  QValue,
  DynRangeDb,
  DynRatio,
  MakeupDb,
  RiderTargetDb,
  RiderSpeedMs,
  SpaceDecayS,
  SpacePreDelayMs,
  SpaceDelayMs,
  CompDistortion,
  BoostDb,
  ClassicThresholdDb,
  TrimDb,
  DaTubeOutputDb,
  FattenerGainDb,
  TapeColor,
  WideGainDb,
  CompAmount,
  AttackShortMs,
  AC1Mode,
  Threshold48Db,
  Threshold18Db,
  CurveBipolar,
  BloomInputDb,
  BloomOutputDb,
  RsInputDb,
  RsOutputDb,
  Ratio2To10,
  ThresholdM40P10Db,
  Unit10,
  Output24Db,
  TapeGainDb,
  Comp48Db,
  Threshold30Db,
  L2ReleaseMs,
  Threshold20Db,
  Margin6Db,
  HybridLowCut,
  HybridLowFreq,
  HybridBoost15,
  HybridMidFreq,
  HybridGain15,
  HybridHighFreq,
  HybridHighBoost,
  HybridHighAtten,
  EqGain16Db,
  EqGain17Db,
  EqGain18Db,
  EqGain20Db,
  EqMaagDb,
  EqAirBoostDb,
  EqMppGainDb,
  EqPultecLowBoostDb,
  EqPultecLowCutDb,
  EqPultecHighBoostDb,
  EqPultecHighCutDb,
  EqConsoleLfHz,
  EqConsoleLmfHz,
  EqConsoleHmfHz,
  EqConsoleHfHz,
  EqConsoleQ,
  EqConsoleMidGainDb,
  EqConsoleHpf,
  EqConsoleLpf,
  Eq88LfHz,
  Eq88LmfHz,
  Eq88HmfHz,
  Eq88HfHz,
  Eq88Q,
  Eq88Hpf,
  Eq88Lpf,
  Channel4Ratio,
  Channel4ThresholdDb,
  Channel4ReleaseMs,
};

struct ControlDesc {
  int param = 0;          // index into the slot's twelve generic controls
  const char* label = ""; // short faceplate label
  const char* name = "";  // host / tooltip name
  ControlFormat format = ControlFormat::Percent;
  bool stepped = false;
  Labels labels{};
  bool toggled = false;
};

struct ModuleDesc {
  ModuleId id = ModuleId::Off;
  const char* name = "Off";
  const char* category = "Off";
  const char* description = "Empty slot";
  bool isEq = false;
  bool isComp = false;
  int model = 0;          // DSP sub-model (compressor voicing)
  int controlCount = 0;
  const ControlDesc* controls = nullptr;
};

namespace detail {

inline constexpr ControlDesc kEq4KControls[] = {
    {kCtlLow, "LOW", "Low", ControlFormat::GainDb},
    {kCtlLowMid, "LOW MID", "Low Mid", ControlFormat::GainDb},
    {kCtlHighMid, "HIGH MID", "High Mid", ControlFormat::GainDb},
    {kCtlHigh, "HIGH", "High", ControlFormat::GainDb},
    {kCtlHpf, "HPF", "High-Pass", ControlFormat::EqHpfHz},
    {kCtlLpf, "LPF", "Low-Pass", ControlFormat::EqLpfHz},
};

inline constexpr ControlDesc kEqHearthControls[] = {
    {kCtlLow, "LOW", "Low", ControlFormat::GainDb},
    {kCtlLowMid, "LOW MID", "Low Mid", ControlFormat::GainDb},
    {kCtlHighMid, "HIGH MID", "High Mid", ControlFormat::GainDb},
    {kCtlHigh, "HIGH", "High", ControlFormat::GainDb},
    {kCtlHpf, "HPF", "High-Pass", ControlFormat::EqHpfHz},
    {kCtlLpf, "LPF", "Low-Pass", ControlFormat::EqLpfHz},
};

inline constexpr ControlDesc kEqTiltControls[] = {
    {0, "TILT", "Tilt", ControlFormat::TiltDb},
    {1, "HPF", "High-Pass", ControlFormat::EqHpfHz},
    {2, "LPF", "Low-Pass", ControlFormat::EqLpfHz},
};

inline constexpr ControlDesc kEqAirControls[] = {
    {0, "AIR", "Air", ControlFormat::AirDb},
    {1, "FREQ", "Frequency", ControlFormat::AirFreqHz},
    {2, "HPF", "High-Pass", ControlFormat::EqHpfHz},
};

inline constexpr ControlDesc kComp76Controls[] = {
    {kCtlThreshold, "THR", "Threshold", ControlFormat::ThresholdDb},
    {kCtlRatio, "RAT", "Ratio", ControlFormat::Ratio},
    {kCtlAttack, "ATK", "Attack", ControlFormat::AttackMs},
    {kCtlRelease, "REL", "Release", ControlFormat::ReleaseMs},
    {kCtlMakeup, "MAKE", "Makeup", ControlFormat::GainDb},
    {kCtlMix, "MIX", "Mix", ControlFormat::Percent},
    {kCtlScHpf, "SC", "Sidechain HPF", ControlFormat::ScHpfHz},
};

inline constexpr ControlDesc kCompOptoControls[] = {
    {0, "PEAK", "Peak Reduction", ControlFormat::Percent},
    {kCtlMakeup, "GAIN", "Gain", ControlFormat::GainDb},
    {kCtlMix, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr const char* kDistortionLabels[] = {
    "Off", "Dist 2", "Dist 3", "Clip",
};

inline constexpr const char* kReelTypes[] = {"Reel", "Cassette"};

inline constexpr ControlDesc kEq510Controls[] = {
    {0, "LOW", "Low", ControlFormat::TiltDb},
    {1, "MID", "Mid", ControlFormat::TiltDb},
    {2, "HIGH", "High", ControlFormat::TiltDb},
    {3, "HPF", "HPF", ControlFormat::EqHpfHz},
};

inline constexpr const char* kL2QuantizeLabels[] = {"16", "18", "20", "22",
                                                    "24"};
inline constexpr const char* kL2DitherLabels[] = {"None", "Type 1", "Type 2"};
inline constexpr const char* kL2ShapingLabels[] = {"None", "Moderate", "Normal",
                                                   "Ultra"};

inline constexpr const char* kDuTapeMachineLabels[] = {
    "Ideal Tape", "80s 2 Tk.", "70s 24Tk.", "60s 2 Tk.", "60s Tube",
    "1/2 M.Tk."};
inline constexpr const char* kDuTapeSpeedLabels[] = {"30 ips", "15 ips",
                                                     "7 1/2 ips"};
inline constexpr const char* kDuTapeNrLabels[] = {"Off", "Type 1", "Type 2",
                                                  "Noiseless"};

inline constexpr const char* kCL1BModeLabels[] = {"Fixed", "Fixed/Manual",
                                                  "Manual"};

inline constexpr const char* kRs124ModelLabels[] = {"60050A", "61010B",
                                                    "60070B"};
inline constexpr const char* kRs124ReleaseLabels[] = {"1", "2", "3",
                                                      "4", "5", "6"};

inline constexpr const char* kCustomLowFreqLabels[] = {"60 Hz", "120 Hz",
                                                       "240 Hz"};
inline constexpr const char* kCustomLowMidFreqLabels[] = {"250 Hz", "500 Hz",
                                                          "1 kHz"};
inline constexpr const char* kCustomHighMidFreqLabels[] = {"1.5 kHz", "3 kHz",
                                                           "6 kHz"};
inline constexpr const char* kCustomHighFreqLabels[] = {"8 kHz", "12 kHz",
                                                        "16 kHz"};

inline constexpr ControlDesc kCustomEqControls[] = {
    {0, "LOW FREQ", "Low Frequency", ControlFormat::Percent, true,
     labels(kCustomLowFreqLabels)},
    {1, "LOW", "Low Gain", ControlFormat::TiltDb},
    {2, "LO MID FREQ", "Low Mid Frequency", ControlFormat::Percent, true,
     labels(kCustomLowMidFreqLabels)},
    {3, "LO MID", "Low Mid Gain", ControlFormat::TiltDb},
    {4, "HI MID FREQ", "High Mid Frequency", ControlFormat::Percent, true,
     labels(kCustomHighMidFreqLabels)},
    {5, "HI MID", "High Mid Gain", ControlFormat::TiltDb},
    {6, "HIGH FREQ", "High Frequency", ControlFormat::Percent, true,
     labels(kCustomHighFreqLabels)},
    {7, "HIGH", "High Gain", ControlFormat::TiltDb},
};

inline constexpr ControlDesc kHybridEqControls[] = {
    {0, "LOW CUT", "Low Cut", ControlFormat::HybridLowCut},
    {1, "LOW FREQ", "Low Frequency", ControlFormat::HybridLowFreq},
    {2, "LOW BOOST", "Low Boost", ControlFormat::HybridBoost15},
    {3, "MID FREQ", "Mid Frequency", ControlFormat::HybridMidFreq},
    {4, "MID", "Mid Gain", ControlFormat::HybridGain15},
    {5, "HIGH FREQ", "High Frequency", ControlFormat::HybridHighFreq},
    {6, "HIGH BOOST", "High Boost", ControlFormat::HybridHighBoost},
    {7, "HIGH ATTEN", "High Attenuation", ControlFormat::HybridHighAtten},
};

inline constexpr ControlDesc kJcO3Controls[] = {
    {0, "THRESHOLD", "Threshold", ControlFormat::Threshold20Db},
    {1, "MARGIN", "Margin", ControlFormat::Margin6Db},
    {2, "CHARACTER", "Character", ControlFormat::Unit10},
    {3, "PREVENT ISP", "Prevent ISP", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcL2Controls[] = {
    {0, "THRESHOLD", "Threshold", ControlFormat::Threshold30Db},
    {1, "CEILING", "Ceiling", ControlFormat::Threshold30Db},
    {2, "AUTO REL", "Auto Release", ControlFormat::Percent, false, {}, true},
    {3, "RELEASE", "Release", ControlFormat::L2ReleaseMs},
    {4, "QUANTIZE", "Quantize", ControlFormat::Percent, true,
     labels(kL2QuantizeLabels)},
    {5, "DITHER", "Dither", ControlFormat::Percent, true,
     labels(kL2DitherLabels)},
    {6, "SHAPING", "Shaping", ControlFormat::Percent, true,
     labels(kL2ShapingLabels)},
};

inline constexpr ControlDesc kJcVBLControls[] = {
    {0, "INPUT", "Input", ControlFormat::Output24Db},
    {1, "COMP", "Comp", ControlFormat::Comp48Db},
    {2, "EMPHASIS", "Emphasis", ControlFormat::Percent},
    {3, "BIAS", "Bias", ControlFormat::Percent},
    {4, "AMP", "Amp", ControlFormat::Percent},
    {5, "BRILL", "Brilliance", ControlFormat::Percent},
    {6, "DRY MIX", "Dry Mix", ControlFormat::Percent},
    {7, "OUTPUT", "Output", ControlFormat::Output24Db},
};

inline constexpr ControlDesc kJcDuTapeControls[] = {
    {0, "INPUT", "Input", ControlFormat::TapeGainDb},
    {1, "OUTPUT", "Output", ControlFormat::TapeGainDb},
    {2, "MACHINE", "Machine Brand", ControlFormat::Percent, true,
     labels(kDuTapeMachineLabels)},
    {3, "SPEED", "Speed", ControlFormat::Percent, true,
     labels(kDuTapeSpeedLabels)},
    {4, "NOISE RED", "Noise Reduction", ControlFormat::Percent, true,
     labels(kDuTapeNrLabels)},
    {5, "DITHER", "Dithering", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcCL1BControls[] = {
    {0, "RATIO", "Ratio", ControlFormat::Ratio2To10},
    {1, "THRESHOLD", "Threshold", ControlFormat::ThresholdM40P10Db},
    {2, "ATTACK", "Attack", ControlFormat::Unit10},
    {3, "RELEASE", "Release", ControlFormat::Unit10},
    {4, "A/R", "A/R Select", ControlFormat::Percent, true,
     labels(kCL1BModeLabels)},
    {5, "OUTPUT", "Output", ControlFormat::Output24Db},
};

inline constexpr ControlDesc kJcRS124Controls[] = {
    {0, "MODEL", "Model", ControlFormat::Percent, true, labels(kRs124ModelLabels)},
    {1, "INPUT", "Input", ControlFormat::RsInputDb},
    {2, "RELEASE", "Release", ControlFormat::Percent, true,
     labels(kRs124ReleaseLabels)},
    {3, "SUPERFUSE", "SuperFuse", ControlFormat::Percent, false, {}, true},
    {4, "OUTPUT", "Output", ControlFormat::RsOutputDb},
    {5, "BOX TONE", "Box Tone", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcBloomControls[] = {
    {0, "INPUT", "Input", ControlFormat::BloomInputDb},
    {1, "EFFECT", "Effect", ControlFormat::Percent},
    {2, "CURVE", "Curve", ControlFormat::CurveBipolar},
    {3, "OUTPUT", "Output", ControlFormat::BloomOutputDb},
    {4, "SPLIT", "Band Split", ControlFormat::Percent, false, {}, true},
    {5, "CLIP", "Clip", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcHyraxControls[] = {
    {0, "INPUT", "Input", ControlFormat::WideGainDb},
    {1, "THR", "Threshold", ControlFormat::Threshold18Db},
    {2, "OUTPUT", "Output", ControlFormat::WideGainDb},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kJcModernLimiterControls[] = {
    {0, "INPUT", "Input", ControlFormat::WideGainDb},
    {1, "THR", "Threshold", ControlFormat::ClassicThresholdDb},
    {2, "OUTPUT", "Output", ControlFormat::WideGainDb},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr const char* kTapeColorLabels[] = {"Normal", "Medium",
                                                   "Bright"};
inline constexpr const char* kAC1ModeLabels[] = {"AC1", "AC101"};

inline constexpr ControlDesc kChannel4CompControls[] = {
    {0, "RATIO", "Ratio", ControlFormat::Channel4Ratio},
    {1, "THRESH", "Threshold", ControlFormat::Channel4ThresholdDb},
    {2, "RELEASE", "Release", ControlFormat::Channel4ReleaseMs},
    {3, "FAST ATTK", "Fast Attack", ControlFormat::Percent, false, {}, true},
    {4, "REL", "Auto Release", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcLMC1Controls[] = {
    {0, "INPUT", "Input", ControlFormat::WideGainDb},
    {1, "THR", "Threshold", ControlFormat::Threshold48Db},
    {2, "OUTPUT", "Output", ControlFormat::WideGainDb},
    {3, "BOX TONE", "Box Tone", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcAC1Controls[] = {
    {0, "INPUT", "Input", ControlFormat::WideGainDb},
    {1, "OUTPUT", "Output", ControlFormat::WideGainDb},
    {2, "DRIVE", "Drive", ControlFormat::TiltDb},
    {3, "COMP", "Comp", ControlFormat::CompAmount},
    {4, "ATK", "Attack", ControlFormat::AttackShortMs},
    {5, "REL", "Release", ControlFormat::GateReleaseMs},
    {6, "MODE", "Mode", ControlFormat::AC1Mode, true, labels(kAC1ModeLabels)},
};

inline constexpr ControlDesc kJcTapeHeadControls[] = {
    {0, "DRIVE", "Drive", ControlFormat::Percent},
    {1, "TRIM", "Trim", ControlFormat::TrimDb},
    {2, "COLOR", "Color", ControlFormat::TapeColor, true,
     labels(kTapeColorLabels)},
    {3, "CLIP", "Clip", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcTubeDriverControls[] = {
    {0, "INPUT", "Input", ControlFormat::TiltDb},
    {1, "DRIVE", "Drive", ControlFormat::Percent},
    {2, "BIAS", "Bias", ControlFormat::Percent},
    {3, "BOOST", "Boost", ControlFormat::Percent, false, {}, true},
    {4, "OUTPUT", "Output", ControlFormat::TiltDb},
};

inline constexpr ControlDesc kJcDaTubeControls[] = {
    {0, "DRIVE", "Drive", ControlFormat::Percent},
    {1, "BALANCE", "Balance", ControlFormat::Percent},
    {2, "OUTPUT", "Output", ControlFormat::DaTubeOutputDb},
    {3, "BITS", "Bit Reduction", ControlFormat::Percent, false, {}, true},
    {4, "FOLD", "Fold Back", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kJcFattenerControls[] = {
    {0, "FATTNESS", "Fattness", ControlFormat::Percent},
    {1, "COLOR", "Color", ControlFormat::Percent},
    {2, "GAIN", "Gain", ControlFormat::FattenerGainDb},
};

inline constexpr ControlDesc kJcClassicLimiterControls[] = {
    {0, "THR", "Threshold", ControlFormat::ClassicThresholdDb},
    {1, "OUTPUT", "Output", ControlFormat::TiltDb},
    {2, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kTameControls[] = {
    {0, "AMOUNT", "Amount", ControlFormat::Percent},
    {1, "FOCUS", "Focus", ControlFormat::Percent},
    {2, "SELECT", "Selectivity", ControlFormat::Percent},
    {3, "SENS", "Sensitivity", ControlFormat::Percent},
    {4, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kEmberControls[] = {
    {0, "AMOUNT", "Amount", ControlFormat::Percent},
    {1, "TONE", "Tone", ControlFormat::TiltDb},
    {2, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kReelControls[] = {
    {0, "TYPE", "Type", ControlFormat::Percent, true, labels(kReelTypes)},
    {1, "DRIVE", "Drive", ControlFormat::Percent},
    {2, "WOW", "Wow", ControlFormat::Percent},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kCompXpressControls[] = {
    {0, "INPUT", "Input", ControlFormat::Percent},
    {kCtlRatio, "RATIO", "Ratio", ControlFormat::Ratio},
    {kCtlAttack, "ATK", "Attack", ControlFormat::AttackMs},
    {kCtlRelease, "REL", "Release", ControlFormat::ReleaseMs},
    {kCtlMakeup, "OUTPUT", "Output", ControlFormat::GainDb},
    {kCtlMix, "MIX", "Mix", ControlFormat::Percent},
    {kCtlScHpf, "SC", "Sidechain HPF", ControlFormat::ScHpfHz},
    {7, "DIST", "Distortion", ControlFormat::CompDistortion, true,
     labels(kDistortionLabels)},
};

inline constexpr ControlDesc kCompVcaControls[] = {
    {kCtlThreshold, "THR", "Threshold", ControlFormat::ThresholdDb},
    {kCtlRatio, "RAT", "Ratio", ControlFormat::Ratio},
    {kCtlAttack, "ATK", "Attack", ControlFormat::AttackMs},
    {kCtlRelease, "REL", "Release", ControlFormat::ReleaseMs},
    {kCtlMakeup, "MAKE", "Makeup", ControlFormat::GainDb},
    {kCtlMix, "MIX", "Mix", ControlFormat::Percent},
    {kCtlScHpf, "SC", "Sidechain HPF", ControlFormat::ScHpfHz},
};

inline constexpr ControlDesc kColourControls[] = {
    {0, "DRIVE", "Drive", ControlFormat::Percent},
    {1, "CHAR", "Character", ControlFormat::Percent},
    {2, "TONE", "Tone", ControlFormat::Percent},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kGateControls[] = {
    {0, "THR", "Threshold", ControlFormat::GateThresholdDb},
    {1, "RANGE", "Range", ControlFormat::RangeDb},
    {2, "ATK", "Attack", ControlFormat::GateAttackMs},
    {3, "REL", "Release", ControlFormat::GateReleaseMs},
    {4, "HOLD", "Hold", ControlFormat::HoldMs},
};

inline constexpr ControlDesc kTransientControls[] = {
    {0, "ATTACK", "Attack", ControlFormat::BipolarPercent},
    {1, "SUSTAIN", "Sustain", ControlFormat::BipolarPercent},
    {2, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kClipControls[] = {
    {0, "DRIVE", "Drive", ControlFormat::ClipDriveDb},
    {1, "CEIL", "Ceiling", ControlFormat::ClipCeilingDb},
    {2, "MODE", "Mode", ControlFormat::ClipMode, true},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr const char* kBleedProfiles[] = {
    "Kick", "Snare", "Tom", "Hat", "Ride", "Room", "OH", "Bus",
};

inline constexpr ControlDesc kBleedOutControls[] = {
    {0, "PROFILE", "Profile", ControlFormat::Percent, true,
     labels(kBleedProfiles)},
    {1, "THR", "Threshold", ControlFormat::GateThresholdDb},
    {2, "DEBLEED", "DeBleed", ControlFormat::Percent},
    {3, "GHOST", "Ghost", ControlFormat::Percent},
    {4, "GHOST ON", "Ghost On", ControlFormat::Percent, false, {}, true},
};

inline constexpr const char* kFilterModeLabels[] = {"LP", "BP", "HP"};
inline constexpr const char* kMotionModeLabels[] = {"Tremolo", "Auto-Pan",
                                                    "Rotary"};

inline constexpr const char* kMainsLabels[] = {"50 Hz", "60 Hz"};

inline constexpr ControlDesc kSpaceReverbControls[] = {
    {0, "SIZE", "Size", ControlFormat::Percent},
    {1, "DECAY", "Decay", ControlFormat::SpaceDecayS},
    {2, "PRE", "Pre-Delay", ControlFormat::SpacePreDelayMs},
    {3, "TONE", "Tone", ControlFormat::Percent},
    {4, "WIDTH", "Width", ControlFormat::Percent},
    {5, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kSpaceDelayControls[] = {
    {0, "TIME", "Time", ControlFormat::SpaceDelayMs},
    {1, "FB", "Feedback", ControlFormat::Percent},
    {2, "TONE", "Tone", ControlFormat::Percent},
    {3, "MOD", "Mod", ControlFormat::Percent},
    {4, "WIDTH", "Width", ControlFormat::Percent},
    {5, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kSpaceModControls[] = {
    {0, "RATE", "Rate", ControlFormat::LfoRateHz},
    {1, "DEPTH", "Depth", ControlFormat::Percent},
    {2, "FB", "Feedback", ControlFormat::Percent},
    {3, "WIDTH", "Width", ControlFormat::Percent},
    {4, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kRiderControls[] = {
    {0, "TARGET", "Target", ControlFormat::RiderTargetDb},
    {1, "SPEED", "Speed", ControlFormat::RiderSpeedMs},
    {2, "RANGE", "Range", ControlFormat::DynRangeDb},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kCleanupControls[] = {
    {0, "DECLICK", "De-Click", ControlFormat::Percent},
    {1, "DEHUM", "De-Hum", ControlFormat::Percent},
    {2, "MAINS", "Mains", ControlFormat::Percent, true, labels(kMainsLabels)},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kDynamicEqControls[] = {
    {0, "FREQ", "Frequency", ControlFormat::FilterCutoffHz},
    {1, "Q", "Q", ControlFormat::QValue},
    {2, "THR", "Threshold", ControlFormat::ThresholdDb},
    {3, "RANGE", "Range", ControlFormat::DynRangeDb},
    {4, "RATIO", "Ratio", ControlFormat::DynRatio},
    {5, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kMultibandControls[] = {
    {0, "LOW", "Low Threshold", ControlFormat::GateThresholdDb},
    {1, "MID", "Mid Threshold", ControlFormat::GateThresholdDb},
    {2, "HIGH", "High Threshold", ControlFormat::GateThresholdDb},
    {3, "RATIO", "Ratio", ControlFormat::DynRatio},
    {4, "ATK", "Attack", ControlFormat::GateAttackMs},
    {5, "REL", "Release", ControlFormat::GateReleaseMs},
    {6, "MAKE", "Makeup", ControlFormat::MakeupDb},
};

inline constexpr ControlDesc kMultibandCompControls[] = {
    {0, "LOW THRESH", "Low Threshold", ControlFormat::GateThresholdDb},
    {1, "MID THRESH", "Mid Threshold", ControlFormat::GateThresholdDb},
    {2, "HIGH THRESH", "High Threshold", ControlFormat::GateThresholdDb},
    {3, "LOW RATIO", "Low Ratio", ControlFormat::DynRatio},
    {4, "MID RATIO", "Mid Ratio", ControlFormat::DynRatio},
    {5, "HIGH RATIO", "High Ratio", ControlFormat::DynRatio},
    {6, "LOW ATTACK", "Low Attack", ControlFormat::GateAttackMs},
    {7, "MID ATTACK", "Mid Attack", ControlFormat::GateAttackMs},
    {8, "HIGH ATTACK", "High Attack", ControlFormat::GateAttackMs},
    {9, "LOW RELEASE", "Low Release", ControlFormat::GateReleaseMs},
    {10, "MID RELEASE", "Mid Release", ControlFormat::GateReleaseMs},
    {11, "HIGH RELEASE", "High Release", ControlFormat::GateReleaseMs},
};

inline constexpr const char* kMeterViewLabels[] = {
    "PEAK", "VU", "SPECTRUM", "STEREO", "GR", "LOUDNESS"};
inline constexpr const char* kMeterScaleLabels[] = {"NARROW", "STANDARD", "WIDE"};

inline constexpr ControlDesc kMeterControls[] = {
    {0, "VIEW", "Meter View", ControlFormat::Percent, true,
     labels(kMeterViewLabels)},
    {1, "SCALE", "Meter Scale", ControlFormat::Percent, true,
     labels(kMeterScaleLabels)},
    {2, "HOLD", "Peak Hold", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kSubControls[] = {
    {0, "FREQ", "Frequency", ControlFormat::SubFreqHz},
    {1, "AMOUNT", "Amount", ControlFormat::Percent},
    {2, "DRIVE", "Drive", ControlFormat::Percent},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kDoubleControls[] = {
    {0, "DELAY", "Delay", ControlFormat::DelayMs},
    {1, "DETUNE", "Detune", ControlFormat::DetuneMs},
    {2, "WIDTH", "Width", ControlFormat::Percent},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kFilterControls[] = {
    {0, "CUTOFF", "Cutoff", ControlFormat::FilterCutoffHz},
    {1, "RES", "Resonance", ControlFormat::Percent},
    {2, "ENV", "Envelope", ControlFormat::BipolarPercent},
    {3, "RATE", "Rate", ControlFormat::LfoRateHz},
    {4, "MODE", "Mode", ControlFormat::FilterMode, true,
     labels(kFilterModeLabels)},
};

inline constexpr ControlDesc kMotionControls[] = {
    {0, "RATE", "Rate", ControlFormat::LfoRateHz},
    {1, "DEPTH", "Depth", ControlFormat::Percent},
    {2, "WIDTH", "Width", ControlFormat::Percent},
    {3, "MODE", "Mode", ControlFormat::MotionMode, true,
     labels(kMotionModeLabels)},
    {4, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kImageControls[] = {
    {0, "WIDTH", "Width", ControlFormat::WidthPercent},
    {1, "MONO", "Mono Maker", ControlFormat::MonoHz},
    {2, "BAL", "Balance", ControlFormat::BipolarPercent},
    {3, "M/S", "M/S", ControlFormat::Percent, false, {}, true},
};

inline constexpr ControlDesc kCrushControls[] = {
    {0, "BITS", "Bits", ControlFormat::CrushBits},
    {1, "RATE", "Rate", ControlFormat::Percent},
    {2, "TONE", "Tone", ControlFormat::CrushToneHz},
    {3, "MIX", "Mix", ControlFormat::Percent},
};

inline constexpr ControlDesc kLimiterControls[] = {
    {0, "INPUT", "Input", ControlFormat::TiltDb},
    {1, "CEIL", "Ceiling", ControlFormat::LimiterCeilingDb},
    {2, "REL", "Release", ControlFormat::LimiterReleaseMs},
    {3, "LINK", "Link", ControlFormat::Percent},
};

inline constexpr ControlDesc kDensityControls[] = {
    {0, "INPUT", "Input", ControlFormat::TiltDb},
    {1, "DENSITY", "Density", ControlFormat::Percent},
    {2, "OUTPUT", "Output", ControlFormat::TiltDb},
};

inline constexpr ControlDesc kDeEssControls[] = {
    {0, "FREQ", "Frequency", ControlFormat::DeEssFreqHz},
    {1, "THR", "Threshold", ControlFormat::ThresholdDb},
    {2, "RANGE", "Range", ControlFormat::DeEssRangeDb},
    {3, "MIX", "Mix", ControlFormat::Percent},
};


// --- EQ Suite modules ------------------------------------------------------

inline constexpr const char* kGraphic10DbLabels[] = {
    "-12 dB", "-10 dB", "-8 dB", "-6 dB", "-4 dB", "-2 dB", "0 dB",
    "+2 dB",  "+4 dB",  "+6 dB", "+8 dB", "+10 dB", "+12 dB"};

inline constexpr ControlDesc kGraphic10Controls[] = {
    {0, "31", "31 Hz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {1, "63", "63 Hz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {2, "125", "125 Hz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {3, "250", "250 Hz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {4, "500", "500 Hz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {5, "1K", "1 kHz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {6, "2K", "2 kHz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {7, "4K", "4 kHz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {8, "8K", "8 kHz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
    {9, "16K", "16 kHz", ControlFormat::Percent, true,
     labels(kGraphic10DbLabels)},
};

inline constexpr const char* kPultecLowFreqRackLabels[] = {
    "20 Hz", "30 Hz", "60 Hz", "100 Hz"};
inline constexpr const char* kPultecHighFreqRackLabels[] = {
    "3 kHz", "4 kHz", "5 kHz", "8 kHz", "10 kHz", "12 kHz", "16 kHz"};
inline constexpr const char* kPultecHighCutFreqRackLabels[] = {
    "5 kHz", "10 kHz", "20 kHz"};

inline constexpr ControlDesc kPultecControls[] = {
    {0, "LOW BOOST", "Low Boost", ControlFormat::EqPultecLowBoostDb},
    {1, "LOW FREQ", "Low Frequency", ControlFormat::Percent, true,
     labels(kPultecLowFreqRackLabels)},
    {2, "LOW ATTEN", "Low Attenuation", ControlFormat::EqPultecLowCutDb},
    {3, "HIGH BOOST", "High Boost", ControlFormat::EqPultecHighBoostDb},
    {4, "HIGH FREQ", "High Frequency", ControlFormat::Percent, true,
     labels(kPultecHighFreqRackLabels)},
    {5, "HIGH ATTEN", "High Attenuation", ControlFormat::EqPultecHighCutDb},
    {6, "ATTEN SEL", "High Atten Frequency", ControlFormat::Percent, true,
     labels(kPultecHighCutFreqRackLabels)},
    {7, "BANDWIDTH", "High Boost Bandwidth", ControlFormat::Percent},
};

inline constexpr ControlDesc kConsoleGControls[] = {
    {0, "LF FREQ", "LF Frequency", ControlFormat::EqConsoleLfHz},
    {1, "LF GAIN", "LF Gain", ControlFormat::EqGain17Db},
    {2, "LMF FREQ", "LMF Frequency", ControlFormat::EqConsoleLmfHz},
    {3, "LMF GAIN", "LMF Gain", ControlFormat::EqConsoleMidGainDb},
    {4, "LMF Q", "LMF Q", ControlFormat::EqConsoleQ},
    {5, "HMF FREQ", "HMF Frequency", ControlFormat::EqConsoleHmfHz},
    {6, "HMF GAIN", "HMF Gain", ControlFormat::EqConsoleMidGainDb},
    {7, "HMF Q", "HMF Q", ControlFormat::EqConsoleQ},
    {8, "HF FREQ", "HF Frequency", ControlFormat::EqConsoleHfHz},
    {9, "HF GAIN", "HF Gain", ControlFormat::EqGain17Db},
    {10, "HPF", "High-Pass Frequency", ControlFormat::EqConsoleHpf},
    {11, "LPF", "Low-Pass Frequency", ControlFormat::EqConsoleLpf},
};

inline constexpr const char* k1073RackHpfLabels[] = {
    "Off", "50 Hz", "80 Hz", "160 Hz", "300 Hz"};
inline constexpr const char* k1073RackLowLabels[] = {
    "35 Hz", "60 Hz", "110 Hz", "220 Hz"};
inline constexpr const char* k1073RackMidLabels[] = {
    "360 Hz", "700 Hz", "1.6 kHz", "3.2 kHz", "4.8 kHz", "7.2 kHz"};

inline constexpr ControlDesc kClassic3BandControls[] = {
    {0, "HPF", "High-Pass Frequency", ControlFormat::Percent, true,
     labels(k1073RackHpfLabels)},
    {1, "LOW FREQ", "Low Frequency", ControlFormat::Percent, true,
     labels(k1073RackLowLabels)},
    {2, "LOW GAIN", "Low Gain", ControlFormat::EqGain16Db},
    {3, "MID FREQ", "Mid Frequency", ControlFormat::Percent, true,
     labels(k1073RackMidLabels)},
    {4, "MID GAIN", "Mid Gain", ControlFormat::EqGain18Db},
    {5, "HIGH GAIN", "High Gain", ControlFormat::EqGain16Db},
    {6, "INPUT XFMR", "Input Transformer", ControlFormat::Percent, true, {},
     true},
    {7, "DRIVE", "Transformer Drive", ControlFormat::Percent},
};

inline constexpr const char* kMaagRackAirLabels[] = {
    "Off", "2.5 kHz", "5 kHz", "10 kHz", "20 kHz", "40 kHz"};

inline constexpr ControlDesc kAirEqControls[] = {
    {0, "SUB 10", "Sub 10 Hz", ControlFormat::EqMaagDb},
    {1, "40", "40 Hz", ControlFormat::EqMaagDb},
    {2, "160", "160 Hz", ControlFormat::EqMaagDb},
    {3, "650", "650 Hz", ControlFormat::EqMaagDb},
    {4, "2.5K", "2.5 kHz", ControlFormat::EqMaagDb},
    {5, "AIR GAIN", "Air Gain", ControlFormat::EqAirBoostDb},
    {6, "AIR BAND", "Air Band", ControlFormat::Percent, true,
     labels(kMaagRackAirLabels)},
};

inline constexpr ControlDesc kConsole4BandControls[] = {
    {0, "LF FREQ", "LF Frequency", ControlFormat::Eq88LfHz},
    {1, "LF GAIN", "LF Gain", ControlFormat::EqGain20Db},
    {2, "LMF FREQ", "LMF Frequency", ControlFormat::Eq88LmfHz},
    {3, "LMF GAIN", "LMF Gain", ControlFormat::EqGain20Db},
    {4, "LMF Q", "LMF Q", ControlFormat::Eq88Q},
    {5, "HMF FREQ", "HMF Frequency", ControlFormat::Eq88HmfHz},
    {6, "HMF GAIN", "HMF Gain", ControlFormat::EqGain20Db},
    {7, "HMF Q", "HMF Q", ControlFormat::Eq88Q},
    {8, "HF FREQ", "HF Frequency", ControlFormat::Eq88HfHz},
    {9, "HF GAIN", "HF Gain", ControlFormat::EqGain20Db},
    {10, "HPF", "High-Pass Frequency", ControlFormat::Eq88Hpf},
    {11, "LPF", "Low-Pass Frequency", ControlFormat::Eq88Lpf},
};

inline constexpr const char* k550aRackLfLabels[] = {
    "30 Hz", "40 Hz", "50 Hz", "100 Hz", "200 Hz", "300 Hz", "400 Hz"};
inline constexpr const char* k550aRackMfLabels[] = {
    "200 Hz", "400 Hz", "600 Hz", "800 Hz", "1.5 kHz", "3 kHz", "5 kHz"};
inline constexpr const char* k550aRackHfLabels[] = {
    "2.5 kHz", "5 kHz", "7 kHz", "10 kHz", "12.5 kHz", "15 kHz", "20 kHz"};
inline constexpr const char* k550aRackGainLabels[] = {
    "-12 dB", "-9 dB", "-6 dB", "-4 dB", "-2 dB", "0 dB",
    "+2 dB",  "+4 dB", "+6 dB", "+9 dB", "+12 dB"};

inline constexpr ControlDesc kStepped3BandControls[] = {
    {0, "LF FREQ", "LF Frequency", ControlFormat::Percent, true,
     labels(k550aRackLfLabels)},
    {1, "LF GAIN", "LF Gain", ControlFormat::Percent, true,
     labels(k550aRackGainLabels)},
    {2, "LF SHELF", "LF Shelf", ControlFormat::Percent, true, {}, true},
    {3, "MF FREQ", "MF Frequency", ControlFormat::Percent, true,
     labels(k550aRackMfLabels)},
    {4, "MF GAIN", "MF Gain", ControlFormat::Percent, true,
     labels(k550aRackGainLabels)},
    {5, "HF FREQ", "HF Frequency", ControlFormat::Percent, true,
     labels(k550aRackHfLabels)},
    {6, "HF GAIN", "HF Gain", ControlFormat::Percent, true,
     labels(k550aRackGainLabels)},
    {7, "HF SHELF", "HF Shelf", ControlFormat::Percent, true, {}, true},
    {8, "BANDPASS", "50 Hz-15 kHz Band-Pass", ControlFormat::Percent, true, {},
     true},
};

inline constexpr const char* kMppRackModeLabels[] = {
    "Out", "Boost", "Cut"};
inline constexpr const char* kMppRackLowLabels[] = {
    "22 Hz", "33 Hz", "47 Hz", "68 Hz", "100 Hz", "150 Hz", "220 Hz",
    "330 Hz", "470 Hz", "680 Hz", "1 kHz"};
inline constexpr const char* kMppRackLmLabels[] = {
    "82 Hz", "120 Hz", "180 Hz", "270 Hz", "390 Hz", "560 Hz", "820 Hz",
    "1.2 kHz", "1.8 kHz", "2.7 kHz", "3.9 kHz"};
inline constexpr const char* kMppRackHmLabels[] = {
    "220 Hz", "330 Hz", "470 Hz", "680 Hz", "1 kHz", "1.5 kHz", "2.2 kHz",
    "3.3 kHz", "4.7 kHz", "6.8 kHz", "10 kHz"};
inline constexpr const char* kMppRackHiLabels[] = {
    "560 Hz", "820 Hz", "1.2 kHz", "1.8 kHz", "2.7 kHz", "3.9 kHz",
    "5.6 kHz", "8.2 kHz", "12 kHz", "16 kHz", "27 kHz"};

inline constexpr ControlDesc kParallelPassiveControls[] = {
    {0, "B1 MODE", "Band 1 Mode", ControlFormat::Percent, true,
     labels(kMppRackModeLabels)},
    {1, "B1 FREQ", "Band 1 Frequency", ControlFormat::Percent, true,
     labels(kMppRackLowLabels)},
    {2, "B1 GAIN", "Band 1 Gain", ControlFormat::EqMppGainDb},
    {3, "B2 MODE", "Band 2 Mode", ControlFormat::Percent, true,
     labels(kMppRackModeLabels)},
    {4, "B2 FREQ", "Band 2 Frequency", ControlFormat::Percent, true,
     labels(kMppRackLmLabels)},
    {5, "B2 GAIN", "Band 2 Gain", ControlFormat::EqMppGainDb},
    {6, "B3 MODE", "Band 3 Mode", ControlFormat::Percent, true,
     labels(kMppRackModeLabels)},
    {7, "B3 FREQ", "Band 3 Frequency", ControlFormat::Percent, true,
     labels(kMppRackHmLabels)},
    {8, "B3 GAIN", "Band 3 Gain", ControlFormat::EqMppGainDb},
    {9, "B4 MODE", "Band 4 Mode", ControlFormat::Percent, true,
     labels(kMppRackModeLabels)},
    {10, "B4 FREQ", "Band 4 Frequency", ControlFormat::Percent, true,
     labels(kMppRackHiLabels)},
    {11, "B4 GAIN", "Band 4 Gain", ControlFormat::EqMppGainDb},
};

inline constexpr ModuleDesc kModules[] = {
    {ModuleId::Off, "Off", "Off", "Empty slot", false, false, 0, 0, nullptr},
    {ModuleId::Eq4K, "4K EQ", "EQ", "Four-band console EQ", true, false, 0,
     static_cast<int>(sizeof(kEq4KControls) / sizeof(kEq4KControls[0])),
     kEq4KControls},
    {ModuleId::EqHearth, "Hearth EQ", "EQ", "Three-band inductor console EQ",
     true, false, 0,
     static_cast<int>(sizeof(kEqHearthControls) / sizeof(kEqHearthControls[0])),
     kEqHearthControls},
    {ModuleId::EqTilt, "Tilt", "EQ", "Broad tilt EQ with filters", true, false,
     0, static_cast<int>(sizeof(kEqTiltControls) / sizeof(kEqTiltControls[0])),
     kEqTiltControls},
    {ModuleId::EqAir, "Air", "EQ", "High-band air lift", true, false, 0,
     static_cast<int>(sizeof(kEqAirControls) / sizeof(kEqAirControls[0])),
     kEqAirControls},
    {ModuleId::Comp76Blue, "76 Blue", "Comp", "FET compressor, blue voicing",
     false, true, 0,
     static_cast<int>(sizeof(kComp76Controls) / sizeof(kComp76Controls[0])),
     kComp76Controls},
    {ModuleId::Comp76Black, "76 Black", "Comp",
     "FET compressor, black voicing", false, true, 1,
     static_cast<int>(sizeof(kComp76Controls) / sizeof(kComp76Controls[0])),
     kComp76Controls},
    {ModuleId::Comp2A, "2A", "Comp", "Optical leveler", false, true, 2,
     static_cast<int>(sizeof(kCompOptoControls) /
                      sizeof(kCompOptoControls[0])),
     kCompOptoControls},
    {ModuleId::Comp3A, "3A", "Comp", "Faster optical leveler", false, true, 3,
     static_cast<int>(sizeof(kCompOptoControls) /
                      sizeof(kCompOptoControls[0])),
     kCompOptoControls},
    {ModuleId::CompVCA, "VCA", "Comp", "Stereo bus VCA compressor", false, true,
     4, static_cast<int>(sizeof(kCompVcaControls) /
                         sizeof(kCompVcaControls[0])),
     kCompVcaControls},
    {ModuleId::ColourValve, "Valve", "Colour", "Valve saturation", false, false,
     0, static_cast<int>(sizeof(kColourControls) / sizeof(kColourControls[0])),
     kColourControls},
    {ModuleId::ColourConsole, "Console", "Colour", "Console saturation", false,
     false, 0,
     static_cast<int>(sizeof(kColourControls) / sizeof(kColourControls[0])),
     kColourControls},
    {ModuleId::ColourBus, "Bus", "Colour", "Bus saturation", false, false, 0,
     static_cast<int>(sizeof(kColourControls) / sizeof(kColourControls[0])),
     kColourControls},
    {ModuleId::ColourTape, "Tape", "Colour", "Tape saturation", false, false, 0,
     static_cast<int>(sizeof(kColourControls) / sizeof(kColourControls[0])),
     kColourControls},
    {ModuleId::ColourTransformer, "Transformer", "Colour",
     "Transformer saturation", false, false, 0,
     static_cast<int>(sizeof(kColourControls) / sizeof(kColourControls[0])),
     kColourControls},
    {ModuleId::DynGate, "Gate", "Dyn", "Expander / gate", false, false, 0,
     static_cast<int>(sizeof(kGateControls) / sizeof(kGateControls[0])),
     kGateControls},
    {ModuleId::DynTransient, "Transient", "Dyn", "Transient shaper", false,
     false, 0,
     static_cast<int>(sizeof(kTransientControls) /
                      sizeof(kTransientControls[0])),
     kTransientControls},
    {ModuleId::DynClip, "Clip", "Dyn", "Soft / hard / diode clipper", false,
     false, 0,
     static_cast<int>(sizeof(kClipControls) / sizeof(kClipControls[0])),
     kClipControls},
    {ModuleId::DynDeEss, "De-Ess", "Dyn", "High-band de-esser", false, false,
     0, static_cast<int>(sizeof(kDeEssControls) / sizeof(kDeEssControls[0])),
     kDeEssControls},
    {ModuleId::Density, "Density", "Colour", "Harmonic density", false, false,
     0, static_cast<int>(sizeof(kDensityControls) /
                         sizeof(kDensityControls[0])),
     kDensityControls},
    {ModuleId::BleedOut, "Bleed Out", "Dyn", "Multiband de-bleed gate", false,
     false, 0,
     static_cast<int>(sizeof(kBleedOutControls) /
                      sizeof(kBleedOutControls[0])),
     kBleedOutControls},
    {ModuleId::Limiter, "Peak Limiter", "Dyn", "Lookahead true-peak limiter",
     false, false, 0,
     static_cast<int>(sizeof(kLimiterControls) /
                      sizeof(kLimiterControls[0])),
     kLimiterControls},
    {ModuleId::Image, "Image", "Space", "Width, mono-maker, balance and M/S",
     false, false, 0,
     static_cast<int>(sizeof(kImageControls) / sizeof(kImageControls[0])),
     kImageControls},
    {ModuleId::Crush, "Crush", "Colour", "Bitcrusher and sample-rate reducer",
     false, false, 0,
     static_cast<int>(sizeof(kCrushControls) / sizeof(kCrushControls[0])),
     kCrushControls},
    {ModuleId::Filter, "Filter", "Dyn", "Envelope / LFO auto-filter", false,
     false, 0,
     static_cast<int>(sizeof(kFilterControls) / sizeof(kFilterControls[0])),
     kFilterControls},
    {ModuleId::Motion, "Motion", "Space", "Tremolo, auto-pan and rotary", false,
     false, 0,
     static_cast<int>(sizeof(kMotionControls) / sizeof(kMotionControls[0])),
     kMotionControls},
    {ModuleId::Sub, "Sub", "Dyn", "Subharmonic synthesizer", false, false, 0,
     static_cast<int>(sizeof(kSubControls) / sizeof(kSubControls[0])),
     kSubControls},
    {ModuleId::Double, "Double", "Space", "Doubler / microshift", false, false, 0,
     static_cast<int>(sizeof(kDoubleControls) / sizeof(kDoubleControls[0])),
     kDoubleControls},
    {ModuleId::DynamicEq, "Dynamic EQ", "Dyn", "Single-band dynamic EQ", false,
     false, 0,
     static_cast<int>(sizeof(kDynamicEqControls) /
                      sizeof(kDynamicEqControls[0])),
     kDynamicEqControls},
    {ModuleId::Multiband, "Multiband", "Dyn", "Three-band compressor", false,
     false, 0,
     static_cast<int>(sizeof(kMultibandControls) /
                      sizeof(kMultibandControls[0])),
     kMultibandControls},
    {ModuleId::Rider, "Rider", "Dyn", "Auto-level / vocal rider", false, false,
     0, static_cast<int>(sizeof(kRiderControls) / sizeof(kRiderControls[0])),
     kRiderControls},
    {ModuleId::Cleanup, "Cleanup", "Dyn", "De-click and de-hum", false, false,
     0,
     static_cast<int>(sizeof(kCleanupControls) / sizeof(kCleanupControls[0])),
     kCleanupControls},
    {ModuleId::SpacePlate, "Plate", "Space", "Plate reverb", false, false, 0,
     static_cast<int>(sizeof(kSpaceReverbControls) /
                      sizeof(kSpaceReverbControls[0])),
     kSpaceReverbControls},
    {ModuleId::SpaceRoom, "Room", "Space", "Room reverb", false, false, 0,
     static_cast<int>(sizeof(kSpaceReverbControls) /
                      sizeof(kSpaceReverbControls[0])),
     kSpaceReverbControls},
    {ModuleId::SpaceHall, "Hall", "Space", "Hall reverb", false, false, 0,
     static_cast<int>(sizeof(kSpaceReverbControls) /
                      sizeof(kSpaceReverbControls[0])),
     kSpaceReverbControls},
    {ModuleId::SpaceSpring, "Spring", "Space", "Spring reverb", false, false, 0,
     static_cast<int>(sizeof(kSpaceReverbControls) /
                      sizeof(kSpaceReverbControls[0])),
     kSpaceReverbControls},
    {ModuleId::SpaceDigital, "Digital", "Space", "Digital delay", false, false,
     0,
     static_cast<int>(sizeof(kSpaceDelayControls) /
                      sizeof(kSpaceDelayControls[0])),
     kSpaceDelayControls},
    {ModuleId::SpaceTape, "Tape", "Space", "Tape delay", false, false, 0,
     static_cast<int>(sizeof(kSpaceDelayControls) /
                      sizeof(kSpaceDelayControls[0])),
     kSpaceDelayControls},
    {ModuleId::SpaceAnalog, "Analog", "Space", "Analog delay", false, false, 0,
     static_cast<int>(sizeof(kSpaceDelayControls) /
                      sizeof(kSpaceDelayControls[0])),
     kSpaceDelayControls},
    {ModuleId::SpacePingPong, "Ping-Pong", "Space", "Ping-pong delay", false,
     false, 0,
     static_cast<int>(sizeof(kSpaceDelayControls) /
                      sizeof(kSpaceDelayControls[0])),
     kSpaceDelayControls},
    {ModuleId::SpaceChorus, "Chorus", "Space", "Chorus", false, false, 0,
     static_cast<int>(sizeof(kSpaceModControls) /
                      sizeof(kSpaceModControls[0])),
     kSpaceModControls},
    {ModuleId::SpaceFlanger, "Flanger", "Space", "Flanger", false, false, 0,
     static_cast<int>(sizeof(kSpaceModControls) /
                      sizeof(kSpaceModControls[0])),
     kSpaceModControls},
    {ModuleId::SpacePhaser, "Phaser", "Space", "Phaser", false, false, 0,
     static_cast<int>(sizeof(kSpaceModControls) /
                      sizeof(kSpaceModControls[0])),
     kSpaceModControls},
    {ModuleId::SpaceDimension, "Dimension", "Space", "Dimension modulation",
     false, false, 0,
     static_cast<int>(sizeof(kSpaceModControls) /
                      sizeof(kSpaceModControls[0])),
     kSpaceModControls},
    {ModuleId::HearthComp, "Hearth Comp", "Comp", "Console compressor", false,
     true, 5,
     static_cast<int>(sizeof(kCompVcaControls) /
                      sizeof(kCompVcaControls[0])),
     kCompVcaControls},
    {ModuleId::Glue, "Glue", "Comp", "Bus glue compressor", false, true, 6,
     static_cast<int>(sizeof(kCompVcaControls) /
                      sizeof(kCompVcaControls[0])),
     kCompVcaControls},
    {ModuleId::CompXpress, "Xpress", "Comp", "Diode-bridge compressor", false,
     true, 7,
     static_cast<int>(sizeof(kCompXpressControls) /
                      sizeof(kCompXpressControls[0])),
     kCompXpressControls},
    {ModuleId::CompDigital, "Digital", "Comp", "Clean digital compressor", false,
     true, 8,
     static_cast<int>(sizeof(kCompVcaControls) /
                      sizeof(kCompVcaControls[0])),
     kCompVcaControls},
    {ModuleId::CompMolot, "Molot", "Comp", "Character compressor", false, true,
     9, static_cast<int>(sizeof(kCompVcaControls) /
                         sizeof(kCompVcaControls[0])),
     kCompVcaControls},
    {ModuleId::CompRed, "Red", "Comp", "British Class-A compressor", false,
     true, 10,
     static_cast<int>(sizeof(kCompVcaControls) /
                      sizeof(kCompVcaControls[0])),
     kCompVcaControls},
    {ModuleId::Reel, "Reel", "Colour", "Reel / cassette tape stage", false,
     false, 0,
     static_cast<int>(sizeof(kReelControls) / sizeof(kReelControls[0])),
     kReelControls},
    {ModuleId::Ember, "Ember", "Colour", "One-knob mastering finish", false,
     false, 0,
     static_cast<int>(sizeof(kEmberControls) / sizeof(kEmberControls[0])),
     kEmberControls},
    {ModuleId::Tame, "Tame", "EQ", "Trowel resonance suppressor", false, false,
     0, static_cast<int>(sizeof(kTameControls) / sizeof(kTameControls[0])),
     kTameControls},
    {ModuleId::Eq510, "510 EQ", "EQ", "Fixed-band console EQ", false, false, 0,
     static_cast<int>(sizeof(kEq510Controls) / sizeof(kEq510Controls[0])),
     kEq510Controls},
    {ModuleId::Pultec, "Passive Program", "EQ",
     "Hardware-accurate passive boost/cut equaliser", true, false, 0,
     static_cast<int>(sizeof(kPultecControls) / sizeof(kPultecControls[0])),
     kPultecControls},
    {ModuleId::JcClassicLimiter, "Classic Limiter", "Dyn",
     "JClones-derived lookahead limiter", false, false, 0,
     static_cast<int>(sizeof(kJcClassicLimiterControls) /
                      sizeof(kJcClassicLimiterControls[0])),
     kJcClassicLimiterControls},
    {ModuleId::JcTapeHead, "Tape Head", "Colour", "JClones tape saturation",
     false, false, 0,
     static_cast<int>(sizeof(kJcTapeHeadControls) /
                      sizeof(kJcTapeHeadControls[0])),
     kJcTapeHeadControls},
    {ModuleId::JcTubeDriver, "Tube Driver", "Colour",
     "JClones tube saturation", false, false, 0,
     static_cast<int>(sizeof(kJcTubeDriverControls) /
                      sizeof(kJcTubeDriverControls[0])),
     kJcTubeDriverControls},
    {ModuleId::JcDaTube, "DaTube", "Colour", "JClones tube saturation", false,
     false, 0,
     static_cast<int>(sizeof(kJcDaTubeControls) /
                      sizeof(kJcDaTubeControls[0])),
     kJcDaTubeControls},
    {ModuleId::JcFattener, "Fattener", "Colour", "JClones soft clipper", false,
     false, 0,
     static_cast<int>(sizeof(kJcFattenerControls) /
                      sizeof(kJcFattenerControls[0])),
     kJcFattenerControls},
    {ModuleId::JcAC1, "AC-1", "Colour", "JClones console channel", false, false,
     0, static_cast<int>(sizeof(kJcAC1Controls) / sizeof(kJcAC1Controls[0])),
     kJcAC1Controls},
    {ModuleId::JcLMC1, "LMC-1", "Comp", "JClones console compressor", false,
     true, 0,
     static_cast<int>(sizeof(kJcLMC1Controls) / sizeof(kJcLMC1Controls[0])),
     kJcLMC1Controls},
    {ModuleId::JcModernLimiter, "Modern Limiter", "Dyn",
     "JClones lookahead limiter", false, false, 0,
     static_cast<int>(sizeof(kJcModernLimiterControls) /
                      sizeof(kJcModernLimiterControls[0])),
     kJcModernLimiterControls},
    {ModuleId::JcHyrax, "Hyrax", "Dyn", "JClones brickwall limiter", false,
     true, 0,
     static_cast<int>(sizeof(kJcHyraxControls) / sizeof(kJcHyraxControls[0])),
     kJcHyraxControls},
    {ModuleId::JcBloom, "Bloom", "Colour", "JClones harmonic enhancer", false,
     false, 0,
     static_cast<int>(sizeof(kJcBloomControls) / sizeof(kJcBloomControls[0])),
     kJcBloomControls},
    {ModuleId::JcRS124, "RS-124", "Comp", "JClones vari-mu compressor", false,
     true, 0,
     static_cast<int>(sizeof(kJcRS124Controls) / sizeof(kJcRS124Controls[0])),
     kJcRS124Controls},
    {ModuleId::JcCL1B, "CL-1B", "Comp", "JClones optical compressor", false,
     true, 0,
     static_cast<int>(sizeof(kJcCL1BControls) / sizeof(kJcCL1BControls[0])),
     kJcCL1BControls},
    {ModuleId::JcDuTape, "DuTape", "Colour", "JClones tape saturator", false,
     false, 0,
     static_cast<int>(sizeof(kJcDuTapeControls) / sizeof(kJcDuTapeControls[0])),
     kJcDuTapeControls},
    {ModuleId::JcVBL, "VBL", "Comp", "JClones tube broadcast limiter", false,
     true, 0,
     static_cast<int>(sizeof(kJcVBLControls) / sizeof(kJcVBLControls[0])),
     kJcVBLControls},
    {ModuleId::JcL2, "L2", "Dyn", "JClones lookahead limiter", false, true, 0,
     static_cast<int>(sizeof(kJcL2Controls) / sizeof(kJcL2Controls[0])),
     kJcL2Controls},
    {ModuleId::JcO3, "O3", "Dyn", "JClones maximizer", false, true, 0,
     static_cast<int>(sizeof(kJcO3Controls) / sizeof(kJcO3Controls[0])),
     kJcO3Controls},
    {ModuleId::HybridEq, "Hybrid EQ", "EQ",
     "Frank-style hybrid console EQ", true, false, 0,
     static_cast<int>(sizeof(kHybridEqControls) /
                      sizeof(kHybridEqControls[0])),
     kHybridEqControls},
    {ModuleId::CustomEq, "Custom EQ", "EQ",
     "Slate Custom Series-inspired broad EQ", true, false, 0,
     static_cast<int>(sizeof(kCustomEqControls) /
                      sizeof(kCustomEqControls[0])),
     kCustomEqControls},
    {ModuleId::MultibandComp, "MB Comp", "Dyn",
     "Three-band compressor with per-band dynamics", false, false, 0,
     static_cast<int>(sizeof(kMultibandCompControls) /
                      sizeof(kMultibandCompControls[0])),
     kMultibandCompControls},
    {ModuleId::Meter, "Meter", "Meter",
     "Peak, VU, spectrum, stereo, GR and loudness meter", false, false, 0,
     static_cast<int>(sizeof(kMeterControls) / sizeof(kMeterControls[0])),
     kMeterControls},
    {ModuleId::EqGraphic10, "Graphic 10", "EQ",
     "Ten-band graphic EQ with proportional Q and 2520 colour", true, false, 0,
     static_cast<int>(sizeof(kGraphic10Controls) /
                      sizeof(kGraphic10Controls[0])),
     kGraphic10Controls},
    {ModuleId::EqConsoleG, "Console G", "EQ",
     "Four-band G-series console EQ with HPF/LPF", true, false, 0,
     static_cast<int>(sizeof(kConsoleGControls) /
                      sizeof(kConsoleGControls[0])),
     kConsoleGControls},
    {ModuleId::EqClassic3Band, "Classic 3-Band", "EQ",
     "Three-band inductor EQ, HPF and optional input transformer", true, false,
     0, static_cast<int>(sizeof(kClassic3BandControls) /
                         sizeof(kClassic3BandControls[0])),
     kClassic3BandControls},
    {ModuleId::EqAirEq, "AIR EQ", "EQ",
     "Fixed-band tone EQ with extended AIR shelf", true, false, 0,
     static_cast<int>(sizeof(kAirEqControls) / sizeof(kAirEqControls[0])),
     kAirEqControls},
    {ModuleId::EqConsole4Band, "Console 4-Band", "EQ",
     "Four-band parametric console EQ with HPF/LPF", true, false, 0,
     static_cast<int>(sizeof(kConsole4BandControls) /
                      sizeof(kConsole4BandControls[0])),
     kConsole4BandControls},
    {ModuleId::EqStepped3Band, "Stepped 3-Band", "EQ",
     "Stepped proportional-Q console EQ with 2520 colour", true, false, 0,
     static_cast<int>(sizeof(kStepped3BandControls) /
                      sizeof(kStepped3BandControls[0])),
     kStepped3BandControls},
    {ModuleId::EqParallelPassive, "Parallel Passive", "EQ",
     "Four parallel passive bands, Boost/Out/Cut", true, false, 0,
     static_cast<int>(sizeof(kParallelPassiveControls) /
                      sizeof(kParallelPassiveControls[0])),
     kParallelPassiveControls},
    {ModuleId::Channel4Comp, "Channel 4 Comp", "Comp",
     "Console channel VCA compressor with soft knee, REL and FAST ATTK", false,
     true, 0,
     static_cast<int>(sizeof(kChannel4CompControls) /
                      sizeof(kChannel4CompControls[0])),
     kChannel4CompControls},
};

static_assert(sizeof(kModules) / sizeof(kModules[0]) == kModuleCount,
              "module registry must cover every module id");

inline constexpr const char* kModuleSources[kModuleCount] = {
    "—", "Suite Channel", "Hearth Channel", "Mastering Suite", "Vocal Suite", "Comp Suite", "Comp Suite", "Comp Suite",
    "Comp Suite", "Comp Suite", "Patina", "Patina", "Patina", "Patina", "Patina", "Suite Channel",
    "Drum Suite", "Drum Suite", "Vocal Suite", "Mastering Suite", "Bleed Out / Drum Suite", "Brick / Mastering Suite", "Suite Rack exclusive", "Suite Rack exclusive",
    "Suite Rack exclusive", "Suite Rack exclusive", "Suite Rack exclusive", "Suite Rack exclusive", "Suite Rack exclusive", "Suite Rack exclusive", "Suite Rack exclusive", "Repair Suite",
    "Space Suite", "Space Suite", "Space Suite", "Space Suite", "Space Suite", "Space Suite", "Space Suite", "Space Suite",
    "Space Suite", "Space Suite", "Space Suite", "Space Suite", "Hearth Channel", "Adhesive", "Comp Suite", "Comp Suite",
    "Comp Suite", "Comp Suite", "Adhesive", "Ember", "Trowel", "Suite Rack exclusive", "EQ Suite", "JClones",
    "JClones", "JClones", "JClones", "JClones", "JClones", "JClones", "JClones", "JClones",
    "JClones", "JClones", "JClones", "JClones", "JClones", "JClones", "JClones", "Suite Rack exclusive",
    "Suite Rack exclusive", "Suite Rack exclusive", "Suite Rack exclusive", "EQ Suite", "EQ Suite", "EQ Suite", "EQ Suite", "EQ Suite",
    "EQ Suite", "EQ Suite", "Suite Channel",
};

constexpr bool moduleSourcesComplete() noexcept {
  for (int i = 0; i < kModuleCount; ++i) {
    if (!kModuleSources[i]) return false;
  }
  return true;
}

static_assert(moduleSourcesComplete(),
              "kModuleSources must fill every module id");

static_assert(sizeof(kModuleSources) / sizeof(kModuleSources[0]) == kModuleCount,
              "kModuleSources must cover every module id");

} // namespace detail

inline const ModuleDesc* moduleDesc(int id) noexcept {
  return validModule(id) ? &detail::kModules[id] : &detail::kModules[0];
}

inline const char* moduleName(int id) noexcept { return moduleDesc(id)->name; }

inline const char* moduleSource(int id) noexcept {
  return validModule(id) ? detail::kModuleSources[id] : "—";
}

inline void applyModuleDefaults(Shared& shared, int slot, int type,
                                bool markDirty = true) {
  const ModuleDesc* d = moduleDesc(type);
  const ModuleId id = d->id;
  auto set = [&](uint32_t param, double value) {
    if (markDirty) {
      shared.set(param, value);
    } else {
      shared.setFromHost(param, value);
    }
  };
  set(slotParam(slot, kSlotOffsetType), static_cast<double>(type));
  set(slotParam(slot, kSlotOffsetBypass), 0.0);
  set(slotParam(slot, kSlotOffsetMix), 100.0);
  set(slotParam(slot, kSlotOffsetGain), 0.0);
  for (int i = 0; i < kRackControlCount; ++i) {
    set(slotParam(slot, kSlotOffsetC0 + i), defaultControlValue(id, i));
  }
}

inline void initializeRack(Shared& shared) {
  for (int slot = 0; slot < kSlotCount; ++slot) {
    applyModuleDefaults(shared, slot, static_cast<int>(ModuleId::Off), false);
  }
  applyModuleDefaults(shared, 0, static_cast<int>(ModuleId::Eq4K), false);
  applyModuleDefaults(shared, 1, static_cast<int>(ModuleId::Comp76Blue), false);
}

} // namespace rack
