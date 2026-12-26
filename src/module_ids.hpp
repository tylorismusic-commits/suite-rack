// Suite Rack — module identifiers and shared control defaults
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

namespace rack {

// Appended-only. The numeric value is stored in host automation and in rack
// state, so never reorder existing entries.
enum class ModuleId : int {
  Off = 0,
  Eq4K,
  EqHearth,
  EqTilt,
  EqAir,
  Comp76Blue,
  Comp76Black,
  Comp2A,
  Comp3A,
  CompVCA,
  ColourValve,
  ColourConsole,
  ColourBus,
  ColourTape,
  ColourTransformer,
  DynGate,
  DynTransient,
  DynClip,
  DynDeEss,
  Density,
  BleedOut,
  Limiter,
  Image,
  Crush,
  Filter,
  Motion,
  Sub,
  Double,
  DynamicEq,
  Multiband,
  Rider,
  Cleanup,
  SpacePlate,
  SpaceRoom,
  SpaceHall,
  SpaceSpring,
  SpaceDigital,
  SpaceTape,
  SpaceAnalog,
  SpacePingPong,
  SpaceChorus,
  SpaceFlanger,
  SpacePhaser,
  SpaceDimension,
  HearthComp,
  Glue,
  CompXpress,
  CompDigital,
  CompMolot,
  CompRed,
  Reel,
  Ember,
  Tame,
  Eq510,
  Pultec,
  JcClassicLimiter,
  JcTapeHead,
  JcTubeDriver,
  JcDaTube,
  JcFattener,
  JcAC1,
  JcLMC1,
  JcModernLimiter,
  JcHyrax,
  JcBloom,
  JcRS124,
  JcCL1B,
  JcDuTape,
  JcVBL,
  JcL2,
  JcO3,
  HybridEq,
  CustomEq,
  MultibandComp,
  Meter,
  EqGraphic10,
  EqConsoleG,
  EqClassic3Band,
  EqAirEq,
  EqConsole4Band,
  EqStepped3Band,
  EqParallelPassive,
  Channel4Comp,
  Count
};

constexpr int kModuleCount = static_cast<int>(ModuleId::Count);

inline constexpr const char* kModuleLabels[] = {
    "Off",       "4K EQ",    "Hearth EQ", "Tilt",      "Air",
    "76 Blue",   "76 Black", "2A",        "3A",        "VCA",
    "Valve",     "Console",  "Bus",       "Tape",      "Transformer",
    "Gate",      "Transient", "Clip",     "De-Ess",   "Density",
    "Bleed Out", "Peak Limiter", "Image", "Crush", "Filter", "Motion",
    "Sub",       "Double",   "Dynamic EQ", "Multiband",
    "Rider",     "Cleanup",  "Plate",    "Room",      "Hall",
    "Spring",    "Digital",  "Tape",     "Analog",    "Ping-Pong",
    "Chorus",    "Flanger",  "Phaser",   "Dimension", "Hearth Comp",
    "Glue",      "Xpress",   "Digital",  "Molot",    "Red",
    "Reel",      "Ember",    "Tame",     "510 EQ",   "Passive Program",
    "Classic Limiter", "Tape Head", "Tube Driver", "DaTube", "Fattener",
    "AC-1",      "LMC-1",    "Modern Limiter", "Hyrax",
    "Bloom",     "RS-124",   "CL-1B",   "DuTape",   "VBL",      "L2",       "O3",       "Hybrid EQ", "Custom EQ", "MB Comp",
    "Meter",     "Graphic 10", "Console G", "Classic 3-Band", "AIR EQ",
    "Console 4-Band", "Stepped 3-Band", "Parallel Passive",
    "Channel 4 Comp",
};

static_assert(sizeof(kModuleLabels) / sizeof(kModuleLabels[0]) == kModuleCount,
              "kModuleLabels must cover every module id");

constexpr int kRackControlCount = 12;

// Shared control indices for the first modules. Later modules can use any of
// the twelve slots; the module descriptor says which ones are visible.
constexpr int kCtlLow = 0;
constexpr int kCtlLowMid = 1;
constexpr int kCtlHighMid = 2;
constexpr int kCtlHigh = 3;
constexpr int kCtlHpf = 4;
constexpr int kCtlLpf = 5;

constexpr int kCtlThreshold = 0;
constexpr int kCtlRatio = 1;
constexpr int kCtlAttack = 2;
constexpr int kCtlRelease = 3;
constexpr int kCtlMakeup = 4;
constexpr int kCtlMix = 5;
constexpr int kCtlScHpf = 6;

inline constexpr bool validModule(int id) noexcept {
  return id >= 0 && id < kModuleCount;
}

inline constexpr bool moduleIsEq(int id) noexcept {
  return id == static_cast<int>(ModuleId::Eq4K) ||
         id == static_cast<int>(ModuleId::EqHearth) ||
         id == static_cast<int>(ModuleId::EqTilt) ||
         id == static_cast<int>(ModuleId::EqAir);
}

inline constexpr bool moduleIsComp(int id) noexcept {
  return id == static_cast<int>(ModuleId::Comp76Blue) ||
         id == static_cast<int>(ModuleId::Comp76Black) ||
         id == static_cast<int>(ModuleId::Comp2A) ||
         id == static_cast<int>(ModuleId::Comp3A) ||
         id == static_cast<int>(ModuleId::CompVCA) ||
         id == static_cast<int>(ModuleId::HearthComp) ||
         id == static_cast<int>(ModuleId::Glue) ||
         id == static_cast<int>(ModuleId::CompXpress) ||
         id == static_cast<int>(ModuleId::CompDigital) ||
         id == static_cast<int>(ModuleId::CompMolot) ||
         id == static_cast<int>(ModuleId::CompRed) ||
         id == static_cast<int>(ModuleId::MultibandComp) ||
         id == static_cast<int>(ModuleId::Channel4Comp);
}

inline constexpr bool moduleIsColour(int id) noexcept {
  return id == static_cast<int>(ModuleId::ColourValve) ||
         id == static_cast<int>(ModuleId::ColourConsole) ||
         id == static_cast<int>(ModuleId::ColourBus) ||
         id == static_cast<int>(ModuleId::ColourTape) ||
         id == static_cast<int>(ModuleId::ColourTransformer);
}

inline constexpr bool moduleIsDynamics(int id) noexcept {
  return id == static_cast<int>(ModuleId::DynGate) ||
         id == static_cast<int>(ModuleId::DynTransient) ||
         id == static_cast<int>(ModuleId::DynClip) ||
         id == static_cast<int>(ModuleId::DynDeEss) ||
         id == static_cast<int>(ModuleId::BleedOut) ||
         id == static_cast<int>(ModuleId::Limiter);
}

inline constexpr bool moduleHasGr(int id) noexcept {
  return moduleIsComp(id) || id == static_cast<int>(ModuleId::DynGate) ||
         id == static_cast<int>(ModuleId::DynDeEss) ||
         id == static_cast<int>(ModuleId::BleedOut) ||
         id == static_cast<int>(ModuleId::Limiter) ||
         id == static_cast<int>(ModuleId::Rider) ||
         id == static_cast<int>(ModuleId::Ember) ||
         id == static_cast<int>(ModuleId::JcClassicLimiter) ||
         id == static_cast<int>(ModuleId::JcAC1) ||
         id == static_cast<int>(ModuleId::JcLMC1) ||
         id == static_cast<int>(ModuleId::JcModernLimiter) ||
         id == static_cast<int>(ModuleId::JcHyrax) ||
         id == static_cast<int>(ModuleId::JcRS124) ||
         id == static_cast<int>(ModuleId::JcCL1B) ||
         id == static_cast<int>(ModuleId::JcVBL) ||
         id == static_cast<int>(ModuleId::JcL2) ||
         id == static_cast<int>(ModuleId::JcO3) ||
         id == static_cast<int>(ModuleId::Channel4Comp);
}

// All controls are normalised to 0..1. The module descriptor maps them to
// labels, formats and DSP behaviour. Having one source of truth here keeps the
// host parameter defaults and the module defaults in step.
constexpr double defaultControlValue(ModuleId id, int control) noexcept {
  switch (id) {
    case ModuleId::Eq4K:
      switch (control) {
        case kCtlLow: return 0.60;
        case kCtlLowMid: return 0.45;
        case kCtlHighMid: return 0.55;
        case kCtlHigh: return 0.57;
        case kCtlHpf: return 0.10;
        case kCtlLpf: return 1.00;
        default: return 0.50;
      }
    case ModuleId::EqHearth:
      switch (control) {
        case kCtlLow: return 0.55;
        case kCtlLowMid: return 0.48;
        case kCtlHighMid: return 0.52;
        case kCtlHigh: return 0.55;
        case kCtlHpf: return 0.08;
        case kCtlLpf: return 1.00;
        default: return 0.50;
      }
    case ModuleId::EqTilt:
      switch (control) {
        case 0: return 0.50;
        case 1: return 0.05;
        case 2: return 1.00;
        default: return 0.50;
      }
    case ModuleId::EqAir:
      switch (control) {
        case 0: return 0.60;
        case 1: return 0.60;
        case 2: return 0.05;
        default: return 0.50;
      }
    case ModuleId::Comp76Blue:
    case ModuleId::Comp76Black:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.50;
        case kCtlAttack: return 0.25;
        case kCtlRelease: return 0.35;
        case kCtlMakeup: return 0.80;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.05;
        default: return 0.50;
      }
    case ModuleId::Comp2A:
    case ModuleId::Comp3A:
      switch (control) {
        case 0: return 0.50;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        default: return 0.50;
      }
    case ModuleId::CompVCA:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.50;
        case kCtlAttack: return 0.25;
        case kCtlRelease: return 0.35;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.05;
        default: return 0.50;
      }
    case ModuleId::ColourValve:
    case ModuleId::ColourConsole:
    case ModuleId::ColourBus:
    case ModuleId::ColourTape:
    case ModuleId::ColourTransformer:
      switch (control) {
        case 0: return 0.45;  // Drive
        case 1: return 0.50;  // Character
        case 2: return 0.50;  // Tone
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::DynGate:
      switch (control) {
        case 0: return 0.50;  // Threshold
        case 1: return 0.50;  // Range
        case 2: return 0.15;  // Attack
        case 3: return 0.35;  // Release
        case 4: return 0.20;  // Hold
        default: return 0.50;
      }
    case ModuleId::DynTransient:
      switch (control) {
        case 0: return 0.50;  // Attack
        case 1: return 0.50;  // Sustain
        case 2: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::DynClip:
      switch (control) {
        case 0: return 0.45;  // Drive
        case 1: return 0.75;  // Ceiling
        case 2: return 0.00;  // Mode: Soft
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::DynDeEss:
      switch (control) {
        case 0: return 0.60;  // Frequency
        case 1: return 0.60;  // Threshold
        case 2: return 0.50;  // Range
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Density:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.50;  // Density
        case 2: return 0.50;  // Output
        default: return 0.50;
      }
    case ModuleId::BleedOut:
      switch (control) {
        case 0: return 0.00;  // Profile: Kick
        case 1: return 0.50;  // Threshold
        case 2: return 0.70;  // DeBleed
        case 3: return 0.75;  // Ghost
        case 4: return 1.00;  // Ghost On
        default: return 0.50;
      }
    case ModuleId::Limiter:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.90;  // Ceiling
        case 2: return 0.50;  // Release
        case 3: return 1.00;  // Link
        default: return 0.50;
      }
    case ModuleId::Image:
      switch (control) {
        case 0: return 0.50;  // Width
        case 1: return 0.00;  // Mono
        case 2: return 0.50;  // Balance
        case 3: return 0.00;  // M/S off
        default: return 0.50;
      }
    case ModuleId::Crush:
      switch (control) {
        case 0: return 1.00;  // Bits: 16
        case 1: return 1.00;  // Rate: full
        case 2: return 1.00;  // Tone: open
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Filter:
      switch (control) {
        case 0: return 0.50;  // Cutoff
        case 1: return 0.20;  // Resonance
        case 2: return 0.50;  // Envelope
        case 3: return 0.50;  // Rate
        case 4: return 0.00;  // Mode: LP
        default: return 0.50;
      }
    case ModuleId::Motion:
      switch (control) {
        case 0: return 0.50;  // Rate
        case 1: return 0.50;  // Depth
        case 2: return 1.00;  // Width
        case 3: return 0.00;  // Mode: Tremolo
        case 4: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Sub:
      switch (control) {
        case 0: return 0.30;  // Frequency
        case 1: return 0.50;  // Amount
        case 2: return 0.20;  // Drive
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Double:
      switch (control) {
        case 0: return 0.30;  // Delay
        case 1: return 0.40;  // Detune
        case 2: return 0.50;  // Width
        case 3: return 0.35;  // Mix
        default: return 0.50;
      }
    case ModuleId::DynamicEq:
      switch (control) {
        case 0: return 0.50;  // Frequency
        case 1: return 0.50;  // Q
        case 2: return 0.60;  // Threshold
        case 3: return 0.50;  // Range
        case 4: return 0.50;  // Ratio
        case 5: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Multiband:
      switch (control) {
        case 0: return 0.50;  // Low threshold
        case 1: return 0.50;  // Mid threshold
        case 2: return 0.50;  // High threshold
        case 3: return 0.30;  // Ratio
        case 4: return 0.20;  // Attack
        case 5: return 0.40;  // Release
        case 6: return 0.00;  // Makeup
        default: return 0.50;
      }
    case ModuleId::Rider:
      switch (control) {
        case 0: return 0.60;  // Target
        case 1: return 0.50;  // Speed
        case 2: return 0.50;  // Range
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Cleanup:
      switch (control) {
        case 0: return 0.50;  // De-click
        case 1: return 0.50;  // De-hum
        case 2: return 0.00;  // Mains 50
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::SpacePlate:
    case ModuleId::SpaceRoom:
    case ModuleId::SpaceHall:
    case ModuleId::SpaceSpring:
      switch (control) {
        case 0: return 0.50;  // Size
        case 1: return 0.18;  // Decay
        case 2: return 0.12;  // Pre-delay
        case 3: return 0.50;  // Tone
        case 4: return 0.70;  // Width
        case 5: return 0.30;  // Mix
        default: return 0.50;
      }
    case ModuleId::SpaceDigital:
    case ModuleId::SpaceTape:
    case ModuleId::SpaceAnalog:
    case ModuleId::SpacePingPong:
      switch (control) {
        case 0: return 0.19;  // Time
        case 1: return 0.35;  // Feedback
        case 2: return 0.50;  // Tone
        case 3: return 0.15;  // Mod
        case 4: return 0.50;  // Width
        case 5: return 0.25;  // Mix
        default: return 0.50;
      }
    case ModuleId::SpaceChorus:
    case ModuleId::SpaceFlanger:
    case ModuleId::SpacePhaser:
    case ModuleId::SpaceDimension:
      switch (control) {
        case 0: return 0.25;  // Rate
        case 1: return 0.50;  // Depth
        case 2: return 0.20;  // Feedback
        case 3: return 0.70;  // Width
        case 4: return 0.40;  // Mix
        default: return 0.50;
      }
    case ModuleId::HearthComp:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.30;
        case kCtlAttack: return 0.40;
        case kCtlRelease: return 0.50;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.10;
        default: return 0.50;
      }
    case ModuleId::Glue:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.20;
        case kCtlAttack: return 0.50;
        case kCtlRelease: return 0.50;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.10;
        default: return 0.50;
      }
    case ModuleId::CompXpress:
      switch (control) {
        case kCtlThreshold: return 0.50;  // Input
        case kCtlRatio: return 0.50;
        case kCtlAttack: return 0.30;
        case kCtlRelease: return 0.40;
        case kCtlMakeup: return 0.50;     // Output
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.10;
        case 7: return 0.00;              // Distortion off
        default: return 0.50;
      }
    case ModuleId::CompDigital:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.50;
        case kCtlAttack: return 0.30;
        case kCtlRelease: return 0.40;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.10;
        default: return 0.50;
      }
    case ModuleId::CompMolot:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.50;
        case kCtlAttack: return 0.30;
        case kCtlRelease: return 0.40;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.10;
        default: return 0.50;
      }
    case ModuleId::CompRed:
      switch (control) {
        case kCtlThreshold: return 0.50;
        case kCtlRatio: return 0.50;
        case kCtlAttack: return 0.30;
        case kCtlRelease: return 0.40;
        case kCtlMakeup: return 0.50;
        case kCtlMix: return 1.00;
        case kCtlScHpf: return 0.10;
        default: return 0.50;
      }
    case ModuleId::Reel:
      switch (control) {
        case 0: return 0.00;  // Reel
        case 1: return 0.20;  // Drive
        case 2: return 0.10;  // Wow
        case 3: return 0.25;  // Mix
        default: return 0.50;
      }
    case ModuleId::Ember:
      switch (control) {
        case 0: return 0.00;  // Amount
        case 1: return 0.50;  // Tone neutral
        case 2: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Tame:
      switch (control) {
        case 0: return 0.00;  // Amount
        case 1: return 0.50;  // Focus
        case 2: return 0.50;  // Selectivity
        case 3: return 0.50;  // Sensitivity
        case 4: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::Eq510:
      switch (control) {
        case 0: return 0.50;  // Low
        case 1: return 0.50;  // Mid
        case 2: return 0.50;  // High
        case 3: return 0.00;  // HPF
        default: return 0.50;
      }
    case ModuleId::Pultec:
      switch (control) {
        case 0: return 0.00;              // Low boost
        case 1: return 2.0 / 3.0;         // Low frequency 60 Hz
        case 2: return 0.00;              // Low atten
        case 3: return 0.00;              // High boost
        case 4: return 0.50;              // High frequency 8 kHz
        case 5: return 0.00;              // High atten
        case 6: return 1.00;              // Atten select 20 kHz
        case 7: return 0.35;              // Bandwidth
        default: return 0.50;
      }
    case ModuleId::EqGraphic10:
      return 0.50;
    case ModuleId::EqConsoleG:
      switch (control) {
        case 0: return 0.40;  // LF frequency
        case 1: return 0.50;  // LF gain
        case 2: return 0.35;  // LMF frequency
        case 3: return 0.50;  // LMF gain
        case 4: return 0.50;  // LMF Q
        case 5: return 0.40;  // HMF frequency
        case 6: return 0.50;  // HMF gain
        case 7: return 0.50;  // HMF Q
        case 8: return 0.50;  // HF frequency
        case 9: return 0.50;  // HF gain
        case 10: return 0.00; // HPF off
        case 11: return 0.00; // LPF off
        default: return 0.50;
      }
    case ModuleId::EqClassic3Band:
      switch (control) {
        case 0: return 0.00;      // HPF off
        case 1: return 2.0 / 3.0; // Low frequency 110 Hz
        case 2: return 0.50;      // Low gain
        case 3: return 0.40;      // Mid frequency 1.6 kHz
        case 4: return 0.50;      // Mid gain
        case 5: return 0.50;      // High gain
        case 6: return 0.00;      // Input transformer off
        case 7: return 0.35;      // Drive
        default: return 0.50;
      }
    case ModuleId::EqAirEq:
      switch (control) {
        case 0: return 0.50;
        case 1: return 0.50;
        case 2: return 0.50;
        case 3: return 0.50;
        case 4: return 0.50;
        case 5: return 0.00; // Air gain
        case 6: return 0.00; // Air band off
        default: return 0.50;
      }
    case ModuleId::EqConsole4Band:
      switch (control) {
        case 10: return 0.00; // HPF off
        case 11: return 0.00; // LPF off
        default: return 0.50;
      }
    case ModuleId::EqStepped3Band:
      switch (control) {
        case 0: return 0.50;            // LF frequency 100 Hz
        case 1: return 0.50;            // LF gain 0 dB
        case 2: return 1.00;            // LF shelf
        case 3: return 1.0 / 3.0;       // MF frequency 600 Hz
        case 4: return 0.50;            // MF gain 0 dB
        case 5: return 0.50;            // HF frequency 10 kHz
        case 6: return 0.50;            // HF gain 0 dB
        case 7: return 1.00;            // HF shelf
        case 8: return 0.00;            // Band-pass off
        default: return 0.50;
      }
    case ModuleId::EqParallelPassive:
      switch (control) {
        case 0: return 0.00; // Band 1 out
        case 1: return 0.40; // 100 Hz
        case 2: return 0.00;
        case 3: return 0.00; // Band 2 out
        case 4: return 0.50; // 560 Hz
        case 5: return 0.00;
        case 6: return 0.00; // Band 3 out
        case 7: return 0.60; // 2.2 kHz
        case 8: return 0.00;
        case 9: return 0.00; // Band 4 out
        case 10: return 0.70; // 8.2 kHz
        case 11: return 0.00;
        default: return 0.50;
      }
    case ModuleId::JcClassicLimiter:
      switch (control) {
        case 0: return 0.75;  // Threshold
        case 1: return 0.50;  // Output
        case 2: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::JcTapeHead:
      switch (control) {
        case 0: return 0.28;  // Drive
        case 1: return 0.86;  // Trim
        case 2: return 0.00;  // Normal
        case 3: return 1.00;  // Clip on
        default: return 0.50;
      }
    case ModuleId::JcTubeDriver:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.20;  // Drive
        case 2: return 0.50;  // Bias
        case 3: return 0.00;  // Boost off
        case 4: return 0.50;  // Output
        default: return 0.50;
      }
    case ModuleId::JcDaTube:
      switch (control) {
        case 0: return 0.30;  // Drive
        case 1: return 1.00;  // Balance
        case 2: return 0.75;  // Output
        case 3: return 0.00;  // Bit reduction off
        case 4: return 0.00;  // Fold back off
        default: return 0.50;
      }
    case ModuleId::JcFattener:
      switch (control) {
        case 0: return 0.00;  // Fattness
        case 1: return 0.00;  // Color
        case 2: return 0.50;  // Gain
        default: return 0.50;
      }
    case ModuleId::JcAC1:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.50;  // Output
        case 2: return 0.50;  // Drive
        case 3: return 0.11;  // Comp
        case 4: return 0.04;  // Attack
        case 5: return 0.57;  // Release
        case 6: return 0.00;  // AC1 mode
        default: return 0.50;
      }
    case ModuleId::JcLMC1:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.50;  // Threshold
        case 2: return 0.50;  // Output
        case 3: return 1.00;  // Box Tone on
        default: return 0.50;
      }
    case ModuleId::JcModernLimiter:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.95;  // Threshold
        case 2: return 0.50;  // Output
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::JcHyrax:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.94;  // Threshold
        case 2: return 0.50;  // Output
        case 3: return 1.00;  // Mix
        default: return 0.50;
      }
    case ModuleId::JcBloom:
      switch (control) {
        case 0: return 0.333;  // Input
        case 1: return 0.00;   // Effect
        case 2: return 0.50;   // Curve
        case 3: return 1.00;   // Output
        case 4: return 0.00;   // Band Split off
        case 5: return 1.00;   // Clip on
        default: return 0.50;
      }
    case ModuleId::JcRS124:
      switch (control) {
        case 0: return 0.00;  // Model 60050A
        case 1: return 0.50;  // Input
        case 2: return 0.60;  // Release position 4
        case 3: return 0.00;  // SuperFuse off
        case 4: return 1.00;  // Output
        case 5: return 1.00;  // Box Tone on
        default: return 0.50;
      }
    case ModuleId::JcCL1B:
      switch (control) {
        case 0: return 0.50;  // Ratio 6:1
        case 1: return 0.80;  // Threshold 0 dB
        case 2: return 0.50;  // Attack 5
        case 3: return 0.50;  // Release 5
        case 4: return 1.00;  // Manual
        case 5: return 0.50;  // Output 0 dB
        default: return 0.50;
      }
    case ModuleId::JcDuTape:
      switch (control) {
        case 0: return 0.667;  // Input 0 dB
        case 1: return 0.667;  // Output 0 dB
        case 2: return 0.00;   // Ideal Tape
        case 3: return 0.00;   // 30 ips
        case 4: return 1.00;   // Noiseless
        case 5: return 1.00;   // Dithering on
        default: return 0.50;
      }
    case ModuleId::JcVBL:
      switch (control) {
        case 0: return 0.50;  // Input
        case 1: return 0.00;  // Comp
        case 2: return 0.50;  // Emphasis
        case 3: return 0.50;  // Bias
        case 4: return 0.00;  // Amp
        case 5: return 0.00;  // Brilliance
        case 6: return 0.00;  // Dry Mix
        case 7: return 0.50;  // Output
        default: return 0.50;
      }
    case ModuleId::JcL2:
      switch (control) {
        case 0: return 1.00;  // Threshold 0 dB
        case 1: return 1.00;  // Ceiling 0 dB
        case 2: return 1.00;  // Auto release on
        case 3: return 0.40;  // Release 2 ms
        case 4: return 1.00;  // 24 bit
        case 5: return 0.50;  // Dither type 1
        case 6: return 0.667; // Normal shaping
        default: return 0.50;
      }
    case ModuleId::JcO3:
      switch (control) {
        case 0: return 1.00;  // Threshold 0 dB
        case 1: return 1.00;  // Margin 0 dB
        case 2: return 0.40;  // Character 4
        case 3: return 0.00;  // Prevent ISP off
        default: return 0.50;
      }
    case ModuleId::HybridEq:
      switch (control) {
        case 0: return 0.000;  // Low cut 20 Hz
        case 1: return 0.465;  // Low frequency 100 Hz
        case 2: return 0.000;  // Low boost 0 dB
        case 3: return 0.500;  // Mid frequency 1 kHz
        case 4: return 0.500;  // Mid gain 0 dB
        case 5: return 0.747;  // High frequency 10 kHz
        case 6: return 0.000;  // High boost 0 dB
        case 7: return 0.000;  // High attenuation 0 dB
        default: return 0.50;
      }
    case ModuleId::CustomEq:
      switch (control) {
        case 0: return 0.500;  // Low 120 Hz
        case 1: return 0.500;  // Low 0 dB
        case 2: return 0.500;  // Low mid 500 Hz
        case 3: return 0.500;  // Low mid 0 dB
        case 4: return 0.500;  // High mid 3 kHz
        case 5: return 0.500;  // High mid 0 dB
        case 6: return 0.500;  // High 12 kHz
        case 7: return 0.500;  // High 0 dB
        default: return 0.50;
      }
    case ModuleId::Channel4Comp:
      switch (control) {
        case 0: return 0.75;  // Ratio 4:1
        case 1: return 0.50;  // Threshold -11 dB
        case 2: return 0.50;  // Release 632 ms
        case 3: return 0.00;  // FAST ATTK off
        case 4: return 0.00;  // REL off
        default: return 0.50;
      }
    case ModuleId::Meter:
      switch (control) {
        case 0: return 0.00;  // View: Peak
        case 1: return 0.50;  // Scale: Standard
        case 2: return 0.00;  // Hold off
        default: return 0.50;
      }
    default:
      return 0.50;
  }
}

} // namespace rack
