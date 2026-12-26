// Suite Rack — renders the panel for visual checks
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cairo.h>
#include <cstdio>
#include <string>
#include "modules.hpp"
#include "params.hpp"
#include "presets.hpp"
#include "ui/panel.hpp"
using namespace rack;
int main(int argc, char** argv) {
  if (argc < 3) return 2;
  const std::string font = argv[1], out = argv[2];
  Shared s;
  initializeRack(s);
  saveUserPreset(userPresetDir(), "Preview Rack", s);
  Panel panel;
  panel.loadFont(font);
  PanelState state;
  cairo_surface_t* surf = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, kPanelWidth, kPanelHeight);
  cairo_t* cr = cairo_create(surf);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-eq.png").c_str());
  // Comp editor on slot 2.
  state.selectedSlot = 1;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-comp.png").c_str());
  state.browserSlot = 1;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-browser.png").c_str());
  state.browserQuery = "cl";
  state.browserSearch = true;
  state.browserFresh = false;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-browser-search.png").c_str());
  state.browserQuery.clear();
  state.browserSearch = false;
  state.browserCategory = 1;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-browser-eq.png").c_str());
  state.browserCategory = 5;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-browser-space.png").c_str());
  state.browserCategory = 0;
  state.browserSlot = -1;
  state.selectedSlot = 4;
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::BleedOut));
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-bleedout.png").c_str());
  state.selectedSlot = 5;
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::Limiter));
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-limiter.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Image));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Crush));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-image.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Filter));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Motion));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-filter.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Sub));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Double));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-sub.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::DynamicEq));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Multiband));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-dyn.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Rider));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Cleanup));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-rider.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::SpacePlate));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::SpaceTape));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::SpaceChorus));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::SpaceHall));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-space.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::HearthComp));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Glue));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::Comp2A));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::CompVCA));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-comp-family.png").c_str());
  applyModuleDefaults(s, 0, static_cast<int>(ModuleId::Comp76Blue));
  applyModuleDefaults(s, 1, static_cast<int>(ModuleId::CompXpress));
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::CompDigital));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Comp3A));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::Comp2A));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::CompVCA));
  state.selectedSlot = 1;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-comp-suite.png").c_str());
  applyModuleDefaults(s, 0, static_cast<int>(ModuleId::CompMolot));
  applyModuleDefaults(s, 1, static_cast<int>(ModuleId::CompRed));
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Comp76Black));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::CompXpress));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::CompDigital));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::CompVCA));
  state.selectedSlot = 0;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-comp-complete.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Reel));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Reel));
  s.set(slotParam(3, kSlotOffsetC0), 1.0);  // cassette
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-reel.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Ember));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Reel));
  s.set(slotParam(2, kSlotOffsetC0), 0.60);
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-ember.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Tame));
  s.set(slotParam(2, kSlotOffsetC0), 0.60);
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-tame.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Eq510));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Pultec));
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.65);
  s.set(slotParam(2, kSlotOffsetC0 + 3), 0.20);
  s.set(slotParam(3, kSlotOffsetC0 + 0), 0.60);  // low boost
  s.set(slotParam(3, kSlotOffsetC0 + 2), 0.20);  // low atten
  s.set(slotParam(3, kSlotOffsetC0 + 3), 0.50);  // high boost
  s.set(slotParam(3, kSlotOffsetC0 + 7), 0.25);  // bandwidth
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-eq-extra.png").c_str());

  // EQ Suite models in the rack (two rows of six slots).
  const ModuleId eqRowA[6] = {
      ModuleId::EqGraphic10, ModuleId::Pultec, ModuleId::EqConsoleG,
      ModuleId::EqClassic3Band, ModuleId::EqAirEq, ModuleId::EqStepped3Band};
  for (int i = 0; i < 6; ++i) {
    applyModuleDefaults(s, i, static_cast<int>(eqRowA[i]));
  }
  s.set(slotParam(0, kSlotOffsetC0 + 2), 0.75);   // graphic 125 +6 dB
  s.set(slotParam(0, kSlotOffsetC0 + 6), 0.25);   // graphic 2k -6 dB
  s.set(slotParam(1, kSlotOffsetC0 + 0), 0.7);
  s.set(slotParam(1, kSlotOffsetC0 + 2), 0.3);
  s.set(slotParam(1, kSlotOffsetC0 + 3), 0.65);
  s.set(slotParam(5, kSlotOffsetC0 + 1), 0.8);
  state.selectedSlot = 1;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-eq-suite.png").c_str());

  const ModuleId eqRowB[6] = {
      ModuleId::Pultec, ModuleId::EqConsole4Band, ModuleId::EqParallelPassive,
      ModuleId::EqGraphic10, ModuleId::EqAirEq, ModuleId::EqConsoleG};
  for (int i = 0; i < 6; ++i) {
    applyModuleDefaults(s, i, static_cast<int>(eqRowB[i]));
  }
  s.set(slotParam(1, kSlotOffsetC0 + 1), 0.72);
  s.set(slotParam(1, kSlotOffsetC0 + 4), 0.72);
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.5);   // Band 1 boost
  s.set(slotParam(2, kSlotOffsetC0 + 2), 0.80);
  s.set(slotParam(2, kSlotOffsetC0 + 4), 0.4);   // Band 2 boost
  s.set(slotParam(2, kSlotOffsetC0 + 5), 0.55);
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-eq-suite-b.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcClassicLimiter));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Limiter));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-jclones.png").c_str());
  applyModuleDefaults(s, 0, static_cast<int>(ModuleId::JcTapeHead));
  applyModuleDefaults(s, 1, static_cast<int>(ModuleId::JcTubeDriver));
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcDaTube));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcFattener));
  state.selectedSlot = 0;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-jclones-sat.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcAC1));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcClassicLimiter));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-jclones-ac1.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcLMC1));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcAC1));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-lmc1.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcModernLimiter));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcClassicLimiter));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::Limiter));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-jclones-limiter.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcHyrax));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcModernLimiter));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcClassicLimiter));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::Limiter));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-hyrax.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcBloom));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcAC1));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::ColourTape));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 1), 0.65);
  s.set(slotParam(2, kSlotOffsetC0 + 2), 0.68);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-bloom.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcRS124));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcLMC1));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcAC1));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 1), 0.72);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-rs124.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcCL1B));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcLMC1));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcAC1));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::HearthComp));
  state.selectedSlot = 2;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-cl1b.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcDuTape));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::ColourTape));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcTapeHead));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::Reel));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 5), 0.0);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-dutape.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcVBL));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcCL1B));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcRS124));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::JcLMC1));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 1), 0.45);
  s.set(slotParam(2, kSlotOffsetC0 + 4), 0.3);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-vbl.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcL2));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcHyrax));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcModernLimiter));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::Limiter));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.7);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-l2.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::JcO3));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::JcL2));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::JcHyrax));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::Limiter));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.8);
  s.set(slotParam(2, kSlotOffsetC0 + 3), 1.0);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-o3.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Eq4K));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Off));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::Off));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::Off));
  state.selectedSlot = 2;
  state.textParam = static_cast<int>(slotParam(2, kSlotOffsetC0));
  state.textBuffer = "7.5";
  state.textFresh = false;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-text-entry.png").c_str());
  state.textParam = -1;
  state.presetOpen = 1;
  state.presetScroll = 0;
  state.presetIndex = kPresetCount;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-presets.png").c_str());
  state.presetOpen = 0;
  state.savePreset = true;
  state.textBuffer = "Drum Bus";
  state.textFresh = false;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-save-preset.png").c_str());
  state.savePreset = false;
  panel.draw(cr, s, state);
  panel.beginTextEntry(s, state, 130, 134);
  for (const char* c = "Tape Head Setting"; *c; ++c) {
    panel.textKey(s, state, 0, *c);
  }
  panel.textKey(s, state, Panel::kTextEnter, 0);
  state.browserSlot = 0;
  state.browserCategory = 6;
  state.browserQuery.clear();
  state.browserSearch = false;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-browser-user.png").c_str());
  state.modulePresetMenu = 0;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-module-preset-menu.png").c_str());
  state.modulePresetMenu = -1;
  state.browserSlot = -1;
  state.browserCategory = 0;
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::HybridEq));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Eq4K));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::EqTilt));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::EqAir));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.30);
  s.set(slotParam(2, kSlotOffsetC0 + 2), 0.45);
  s.set(slotParam(2, kSlotOffsetC0 + 4), 0.62);
  s.set(slotParam(2, kSlotOffsetC0 + 6), 0.40);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-hybrid-eq.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::CustomEq));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::HybridEq));
  applyModuleDefaults(s, 4, static_cast<int>(ModuleId::Eq4K));
  applyModuleDefaults(s, 5, static_cast<int>(ModuleId::EqTilt));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 1), 0.72);
  s.set(slotParam(2, kSlotOffsetC0 + 3), 0.42);
  s.set(slotParam(2, kSlotOffsetC0 + 5), 0.60);
  s.set(slotParam(2, kSlotOffsetC0 + 7), 0.76);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-custom-eq.png").c_str());
  applyModuleDefaults(s, 0, static_cast<int>(ModuleId::Comp76Blue));
  state.selectedSlot = 0;
  state.browserSlot = 0;
  state.browserCategory = 6;
  state.browserPresetFilter = true;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(
      surf, (out + "/rack-browser-module-presets.png").c_str());
  state.browserSlot = -1;
  state.browserCategory = 0;
  state.browserPresetFilter = false;
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::MultibandComp));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Multiband));
  state.selectedSlot = 2;
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.55);
  s.set(slotParam(2, kSlotOffsetC0 + 2), 0.40);
  s.set(slotParam(2, kSlotOffsetC0 + 4), 0.65);
  s.set(slotParam(2, kSlotOffsetC0 + 10), 0.30);
  s.set(slotParam(2, kSlotOffsetMix), 75.0);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-mbcomp.png").c_str());
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::Meter));
  applyModuleDefaults(s, 3, static_cast<int>(ModuleId::Multiband));
  state.selectedSlot = 2;
  s.slotMeter[2].field[kMeterPeakL].store(-12.4f);
  s.slotMeter[2].field[kMeterPeakR].store(-14.1f);
  s.slotMeter[2].field[kMeterHoldL].store(-9.2f);
  s.slotMeter[2].field[kMeterHoldR].store(-11.0f);
  s.slotMeter[2].field[kMeterRmsL].store(-18.3f);
  s.slotMeter[2].field[kMeterRmsR].store(-19.0f);
  s.slotMeter[2].field[kMeterVu].store(1.6f);
  s.slotMeter[2].field[kMeterCorrelation].store(-0.18f);
  s.slotMeter[2].field[kMeterGr].store(4.2f);
  s.slotMeter[2].field[kMeterLufsM].store(-14.2f);
  s.slotMeter[2].field[kMeterLufsS].store(-13.7f);
  for (int i = 0; i < kMeterSpectrumBins; ++i) {
    const float t = static_cast<float>(i) / (kMeterSpectrumBins - 1);
    const float hump = std::exp(-std::pow((t - 0.25f) / 0.18f, 2.0f));
    const float top = std::exp(-std::pow((t - 0.72f) / 0.10f, 2.0f));
    s.meterSpectrum[i].store(-74.0f + 58.0f * hump + 38.0f * top);
  }
  for (int i = 0; i < 64; ++i) {
    state.grHistory[2][i] = 3.0f + 2.5f * std::sin(i * 0.28f);
  }
  for (int v = 0; v < 6; ++v) {
    s.set(slotParam(2, kSlotOffsetC0 + 0), static_cast<double>(v) / 5.0);
    panel.tick(s, state);
    panel.draw(cr, s, state);
    char name[64];
    std::snprintf(name, sizeof(name), "/rack-meter-%d.png", v);
    cairo_surface_write_to_png(surf, (out + name).c_str());
  }
  s.set(slotParam(2, kSlotOffsetC0 + 0), 0.0);
  state.browserSlot = -1;
  state.browserCategory = 0;
  state.browserPresetFilter = false;
  applyModuleDefaults(s, 1, static_cast<int>(ModuleId::Channel4Comp));
  applyModuleDefaults(s, 2, static_cast<int>(ModuleId::CompVCA));
  state.selectedSlot = 1;
  s.slotGrDb[1].store(5.5f);
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-channel4comp.png").c_str());
  state.aboutOpen = true;
  panel.draw(cr, s, state);
  cairo_surface_write_to_png(surf, (out + "/rack-about.png").c_str());
  cairo_destroy(cr);
  cairo_surface_destroy(surf);
  std::printf("wrote rack-eq.png and rack-comp.png\n");
  return 0;
}
