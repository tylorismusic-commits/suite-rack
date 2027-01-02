# Changelog

## 0.54.1 — 2027-01-02

- Fixed the macOS CLAP bundle's Info.plist, which was still hard-coded to
  0.52.0 while the plug-in and wrappers were 0.54.0. Hosts cached the old CLAP
  bundle and kept showing the pre-Channel 4 Comp/EQ Suite version. The plist is
  now generated from `src/version.hpp` at configure time and the bundle
  version is 0.54.1.

## 0.54.0 — 2026-12-25

- New **Channel 4 Comp** compressor module: the console channel VCA
  compressor from hearth-dsp (`Channel4Comp`) with a soft knee, RMS-weighted
  stereo-linked detector, continuous 1:1..infinity:1 ratio, +4..-26 dB
  threshold, 0.1..4 s release, program-dependent REL auto release and
  FAST ATTK (3 ms / 30 ms), and no make-up stage.  Charcoal 500-series face
  with grey knobs and pale FAST ATTK / REL buttons.
- Integrated the eight EQ Suite hardware-accurate EQ models as rack modules:
  Graphic 10, Passive Program, Console G, Classic 3-Band, AIR EQ, Console
  4-Band, Stepped 3-Band and Parallel Passive (sources shown as EQ Suite in the
  browser/About page).
- Replaced the old simple Pultec module with the EQ Suite Passive Program
  model: the exact passive boost/cut WDF network, including the low boost+cut
  "trick" and independent high-cut shelf, now runs in Suite Rack.
- Compact rack control sets expose the key hardware controls within the
  12-control slot limit; 12-control EQ modules use the readable horizontal
  fader layout.
- Fixed dense knob-row label/value overlap in slot cards.

## 0.53.0 — 2026-12-14

- Compressor modules updated from hearth-dsp 0.5.0: the 76Blue/76Black FET,
  2A/3A optical and Xpress models carry the RELIC- and UAD-informed tuning,
  corrected 76 attack/release direction and ALL slope, and the reworked
  Xpress clean/Dist 2/Dist 3 voices. Model trims stay level-matched at noon.

## 0.52.0 — 2026-11-19

- New **Meter** module: a pass-through rack unit that measures the signal
  where it is inserted. Views are **Peak**, **VU**, **Spectrum**,
  **Stereo/correlation**, **Gain Reduction** from earlier dynamics slots, and
  **Loudness** (K-weighted momentary/short-term).
- The meter card has **VIEW**, **PEAK HOLD**, **SCALE** and **RESET** controls
  and hides the slot MIX/GAIN controls.
- CLAP and LV2 publish per-slot meter values and the spectrum; LV2 adds the
  meter ports and a meter-reset control port. The module is bit-transparent
  and does not change latency.

## 0.51.2 — 2026-11-19

- **MB Comp** faders now use readable labels: `LOW THRESH`, `MID THRESH`,
  `HIGH THRESH`, then the corresponding `RATIO`, `ATTACK` and `RELEASE`
  controls. The old `LOWT / MIDT / HIGHT` abbreviations were easy to misread
  as “LOW 1 / MID 1 / HIGH 1”.

## 0.51.1 — 2026-11-19

- **MB Comp** now draws its twelve controls plus MIX and GAIN as horizontal
  faders instead of a 2×6 knob grid. This removes the label collisions and
  the MIX/GAIN overlap in the slot card; dragging, wheel, right-click typed
  values and double-click reset all work on the faders.

## 0.51.0 — 2026-11-19

- External side-chain input: a second stereo input in CLAP and
  `sc_in_l`/`sc_in_r` in LV2, enabled from the **EXT SC** header switch.
  Compressor slots use it for detection.
- New **MB Comp** module: three-band compressor with per-band threshold,
  ratio, attack and release. Crossovers are fixed at 200 Hz and 2 kHz; use the
  slot gain for makeup.
- The module catalog now has 73 entries.

## 0.50.0 — 2026-11-19

- Preset import/export (button and drag-drop) alongside save, rename and
  delete.
- Whole-rack A/B compare in the header, with COPY and both sides stored in
  host state. Old version-2 states load and seed both sides from the live
  rack values.

## 0.49.0-m2 — 2026-11-18

Full interaction and edge-case audit.

Fixed

- The LV2 manifest was missing its `doap:` prefix; strict hosts and lilv
  rejected the bundle. Added.
- Typed values: Clip mode names (Soft / Hard / Diode) now parse, and De-Ess
  and Crush kHz values convert correctly.
- Clip mode is a proper 3-position stepped control.
- The preset list gap above the footer no longer selects a hidden preset,
  and the list has breathing room above its buttons.
- CLAP latency changes are queued and reported on the main thread when a
  module with lookahead is added or removed mid-session.

Audit coverage added

- All 72 modules finite and audible at 48 and 96 kHz.
- Every module with all controls at 0 and 1.
- All 5,184 ordered module pairs: finite, worst peak 1.11.
- 200 random six-slot racks: finite, worst peak 1.89.
- State round-trip for every module and all 12 controls.
- Typed-value round-trip for every module control.
- All 72 modules swept through the LV2 wrapper with tone and silence; no
  non-finite output. DuTape's intentional tape noise (~-75 dB) is the only
  idle signal.
- Compressor GR and bypass transparency tested.

## 0.48.2-m2 — 2026-11-18

- Implemented the CLAP gain-adjustment-metering extension so REAPER shows the
  Suite Rack gain-reduction meter. The reported value is the largest active
  slot reduction, in negative dB.

## 0.48.1-m2 — 2026-11-18

- CLAP now pushes gain-reduction value events for its read-only Slot GR
  parameters, so hosts that update from parameter events see the meters move.
- Fixed LV2 metadata: `lv2:integer`/`lv2:toggled` are now port properties,
  port groups have symbols, and the UI feature declarations validate.
- `lv2_validate` reports zero errors for the plugin, manifest and preset files.
- Reset preset delete confirmation when the rack preset browser is closed.

## 0.48.0-m2 — 2026-11-18

- User rack presets can be renamed and deleted from the rack preset browser.
- Right-clicking a user module preset opens RENAME / DELETE / CANCEL actions,
  with a confirmation step before deleting.
- CLAP automation now shows module-aware control names, hides unused controls,
  numbers slots from 1, and rescans after module changes.
- LV2 module groups use one-based slot names and clearer "Module Control N"
  names.
- Gain reduction is available to hosts through LV2 slot GR output ports and
  read-only CLAP Slot GR parameters. LV2 GR ports are no longer marked
  not-on-GUI.

## 0.47.0-m2 — 2026-11-18

- Typed knob values now recognise units (`12k`, `250ms`, `1.5s`, `7.5dB`,
  `50%`, `4:1`) and snap stepped controls, ratios and model selectors to the
  closest available option.
- Typed labels and model names accept unique prefixes and fuzzy matches.

## 0.46.0-m2 — 2026-11-18

- Public alpha readiness pass.
- Ember now has tone and mix controls, bringing every active module into the
  3-8 primary-control rule.
- Replaced Hyrax's per-sample deque with a preallocated sliding window for
  real-time-safe audio processing.
- Added descriptor and factory-preset validation tests, plus a 96 kHz sweep.
- Rack presets now reset slot bypass, mix and gain before loading.
- Preset browser scrolls to the current preset and clears search when changing
  category.
- Updated JClones attribution for the complete port set, installed the licence
  files, and documented public-alpha limitations.

## 0.45.0-m2 — 2026-11-18

- Added Custom EQ: a four-band broad-stroke EQ inspired by the Slate Custom
  Series. Each band has three fixed frequency choices, separate boost/cut
  shapes and a gentle line-stage colour.
- Added Vocal Sheen, Drum Punch, Bass Weight and Mix Air factory presets.

## 0.44.0-m2 — 2026-11-18

- Fixed the typing cursor shifting the entered text left and right as it
  blinked. Text stays fixed and the cursor is drawn after it.

## 0.43.0-m2 — 2026-11-18

- Wrapped long module preset names onto two lines inside browser cards so
  they no longer spill into neighbouring options.
- Shrunk the source line slightly for wrapped names to keep the card readable.

## 0.42.0-m2 — 2026-11-18

- Moved SAVE next to the PRESETS header button.
- Expanded the factory rack presets to eleven chains, including Mix Bus Glue,
  Bass DI, Vocal Air, Drum Room, Mastering Chain, Space Vocal, Guitar Spring
  and Parallel Smash.
- Added a PRESET button to every loaded module card. It opens the browser's
  PRESETS tab filtered to that module.
- Kept the PRESETS tab available for browsing all factory and user module
  presets.

## 0.41.0-m2 — 2026-11-18

- Added Hybrid EQ: a Frank-style Helios/Pultec/API/Neve hybrid with low cut,
  low boost, API midrange, Neve high boost and Pultec high attenuation.
- Added a full rack preset browser from the preset bar and header PRESETS
  button, listing factory and user racks.
- Removed the inactive 6 SLOTS and SERIAL header pills.
- About now describes each module's character instead of listing controls.
- Added factory module presets modelled on Comp Suite, Space Suite, Bleed Out,
  Trowel and Ember.
- Fixed the 2A factory preset control indices and the O3 ISP phase detector;
  refreshed the RS-124 input filter on sample-rate changes.

## 0.40.0-m2 — 2026-11-18

- Added user module presets. Right-click a module name, type a name and press
  Enter to save that module's type and controls.
- Saved module presets appear in the browser's USER tab and load into any slot.
- Module preset files live in `$XDG_CONFIG_HOME/SuiteRack/module-presets` or
  `~/.config/SuiteRack/module-presets`.

## 0.39.0-m2 — 2026-11-18

- Added a 96 kHz run to the full module sweep so every module is checked at
  both 48 kHz and 96 kHz.

## 0.38.0-m2 — 2026-11-18

- Added user rack presets. SAVE in the header opens a name field, writes a
  `.suite-rack` file, and adds the preset to the preset bar after the factory
  presets.
- User presets are stored in `$XDG_CONFIG_HOME/SuiteRack/presets` or
  `~/.config/SuiteRack/presets` and are shared by the CLAP and LV2 builds.

## 0.37.0-m2 — 2026-11-18

- Added a live search field to the module browser. It matches module names and
  categories and keeps a stable eight-row result panel.
- Choosing a result or cancelling clears the query.

## 0.36.0-m2 — 2026-11-18

- Right-click a knob to type an exact value, with Enter to apply and Escape to
  cancel. The first keystroke replaces the current value.
- Typed-value parsing now covers every module control format.

## 0.35.0-m2 — 2026-11-18

- Added JClones O3 maximizer with input drive, margin, character and
  prevent-ISP.
- O3 uses 5x oversampled peak detection, max hold, windowed attack FIR and
  adaptive release, and reports latency and gain reduction.
- The JClones port set is now complete.

## 0.34.0-m2 — 2026-11-18

- Added JClones L2 lookahead limiter with threshold, ceiling, auto release,
  release, quantize, dither and shaping.
- L2 uses dual moving-average smoothing, program-dependent auto release and
  the original IDR dither/noise-shaping stage, and reports latency and gain
  reduction.

## 0.33.0-m2 — 2026-11-18

- Added JClones VBL tube broadcast limiter with input, comp, emphasis, bias,
  amp, brilliance, dry mix and output.
- VBL runs its two-band feedback compressor and tube saturator with stereo
  link and transformer always on, and reports gain reduction.

## 0.32.0-m2 — 2026-11-18

- Added JClones DuTape tape saturator with input, output, six machine
  profiles, three speeds, noise reduction and dithering.

## 0.31.0-m2 — 2026-11-18

- Added JClones CL-1B optical compressor with ratio, threshold, attack,
  release, fixed/manual mode and output gain.
- CL-1B uses the measured optical detector tables and reports gain reduction.

## 0.30.0-m2 — 2026-11-18

- Added JClones RS-124 vari-mu compressor with model, input, release,
  SuperFuse, output and box tone.
- RS-124 uses the measured JClones gain, release and gain-reduction tables
  with cubic-spline interpolation and reports gain reduction.

## 0.29.0-m2 — 2026-11-18

- Added JClones Bloom harmonic enhancer with input, effect, curve, output,
  band split and clip.
- Bloom is the renamed JClones Inflator port.

## 0.28.0-m2 — 2026-11-18

- Added JClones Hyrax brickwall limiter with input, threshold, output and mix.
- Hyrax uses JClones' sliding-max attack, linear-phase attack filter and hold
  stage, reports gain reduction and its latency.

## 0.27.0-m2 — 2026-11-18

- Added JClones Modern Limiter with input, threshold, output and mix.
- Modern Limiter reports its 0.18 ms lookahead latency and gain reduction.

## 0.26.0-m2 — 2026-11-18

- Added JClones LMC-1 console compressor with input, threshold, output and
  box tone.
- LMC-1 is labelled JClones and reports gain reduction.

## 0.25.0-m2 — 2026-11-18

- Added JClones AC-1 console channel with input, output, drive, comp, attack,
  release and AC1/AC101 mode. Auto gain and stereo link are fixed internally
  to keep the faceplate inside the 500-series control budget.
- AC-1 is labelled JClones and keeps the MIT attribution.

## 0.24.0-m2 — 2026-11-18

- Added JClones Tape Head, Tube Driver, DaTube and Fattener.
- All four are labelled JClones and keep the MIT attribution.
- They live in hearth-dsp and are consumed through the submodule.

## 0.23.0-m2 — 2026-11-17

- Added the first JClones-derived module: Classic Limiter, with threshold,
  output and mix.
- Classic Limiter reports its 3 ms lookahead latency and gain reduction.
- The JClones-derived limiter lives in hearth-dsp.

## 0.22.0-m2 — 2026-11-17

- Added the 510 EQ: low, mid, high and HPF.
- Added the Pultec: low boost/attenuation, high boost/attenuation and
  bandwidth.
- Both live in hearth-dsp and are consumed through the submodule.

## 0.21.0-m2 — 2026-11-17

- Added Tame: Amount, Focus, Selectivity, Sensitivity and Mix.
- Tame is the Trowel adaptive resonance suppressor.
- Tame lives in hearth-dsp and is consumed through the submodule.

## 0.20.0-m2 — 2026-11-17

- Added Ember: one-knob mastering finish with tone, glue, harmonics and air.
- Ember lives in hearth-dsp and is consumed through the submodule.

## 0.19.0-m2 — 2026-11-17

- Added Reel: reel/cassette tape stage with type, drive, wow and mix.
- Reel reports its 4 ms transport latency to the rack.
- Reel lives in hearth-dsp and is consumed through the submodule.

## 0.18.0-m2 — 2026-11-17

- Added Comp Suite Molot and Red compressor modules.
- Comp Suite is now fully represented in the rack except for Easy, which is
  intentionally omitted.
- Added the two models to hearth-dsp.

## 0.17.0-m2 — 2026-11-17

- Added Comp Suite Xpress and Digital compressor modules.
- Xpress exposes Input, Ratio, Attack, Release, Output, Mix, SC HPF and
  distortion mode.
- Digital exposes Threshold, Ratio, Attack, Release, Makeup, Mix and SC HPF.
- Easy is intentionally omitted.
- Added the two models to hearth-dsp.

## 0.16.1-m2 — 2026-11-17

- Every browser option now shows its source Suite.
- Completed source labels for all modules, including Space Suite and Repair
  Suite.
- Added a compile-time guard against missing source labels.
- Recentered the Choose Module popup and its option grid.

## 0.16.0-m2 — 2026-11-17

- Added Hearth Comp and Glue compressor modules.
- Both use the shared VCA engine with their own output colour.
- Added the two models to hearth-dsp.

## 0.15.1-m2 — 2026-11-17

- Space is now its own browser category, containing reverbs, delays,
  modulation, Image, Motion and Double.
- The About reference now scrolls with the wheel or UP/DOWN buttons.
- It shows two readable columns instead of a crowded three-column table.

## 0.15.0-m2 — 2026-11-17

- Added the twelve Space modules: Plate, Room, Hall, Spring, Digital, Tape,
  Analog, Ping-Pong, Chorus, Flanger, Phaser and Dimension.
- Added the SPACE browser category.
- Space DSP lives in hearth-dsp and is consumed through the submodule.
- The About reference now uses three columns for the larger catalog.

## 0.14.0-m2 — 2026-11-17

- Added Rider: target, speed, range and mix.
- Added Cleanup: de-click, de-hum, 50/60 Hz mains and mix.
- Rider and Cleanup live in hearth-dsp and are consumed through the submodule.

## 0.13.0-m2 — 2026-11-17

- Added Dynamic EQ: frequency, Q, threshold, range, ratio and mix.
- Added Multiband: per-band thresholds, shared ratio/attack/release and makeup.
- Dynamic EQ and Multiband live in hearth-dsp and are consumed through the
  submodule.

## 0.12.1-m2 — 2026-11-17

- Drag reorder now updates the rack live as the pointer crosses slots.
- The whole module card is draggable, not only the name button.
- The module browser resizes to the number of options in the selected category.
- The About reference explains click-to-browse and drag-to-reorder.

## 0.12.0-m2 — 2026-11-17

- Drag a module name onto another slot to reorder the rack.
- Intervening modules shift to fill the gap instead of swapping.
- The dragged module follows the cursor as a floating name tag and the target
  slot is highlighted.
- Clicking a module name still opens the browser when there is no drag.
- Replaced the M2 pill with an ABOUT reference listing each module's source,
  controls and attributions.
- Renamed the tagline to "Virtual 500 Series Mix Rack".

## 0.11.0-m2 — 2026-11-17

- Added Sub: tracking frequency, amount, drive and mix.
- Added Double: delay, detune, width and mix.
- Sub and Double live in hearth-dsp and are consumed through the submodule.

## 0.10.0-m2 — 2026-11-17

- Added Filter: cutoff, resonance, envelope amount, LFO rate and LP/BP/HP mode.
- Added Motion: tremolo, auto-pan and rotary with rate, depth, width and mix.
- Mode buttons now sit just above the MIX/GAIN labels instead of over knobs.
- Filter and Motion live in hearth-dsp and are consumed through the submodule.

## 0.9.0-m2 — 2026-11-17

- Added Image: width, mono-maker, balance and an M/S monitor toggle.
- Added Crush: bit depth, sample-rate reduction, tone and mix.
- Image and Crush live in hearth-dsp and are consumed through the submodule.

## 0.8.2-m2 — 2026-11-17

- Replaced the category-based module dispatch with an explicit ModuleId switch.
- Added `-Werror=switch` to the engine-bearing targets, so adding a module
  without wiring its processing branch is now a compile error.

## 0.8.1-m2 — 2026-11-17

- Fixed the Peak Limiter being skipped by the rack engine dispatch.
- Added engine and panel regression tests for Peak Limiter gain reduction,
  ceiling behaviour, latency and module selection.
- Bleed Out and Peak Limiter now both run through the dynamics dispatch.

## 0.8.0-m2 — 2026-11-17

- Added the Peak Limiter module with Input, Ceiling, Release and Link.
- Bleed Out now has an automated GHOST ON toggle next to the Ghost knob.
- Fixed Bleed Out not being processed in the rack engine dispatch.
- Peak Limiter and Bleed Out contribute lookahead latency to the rack.
- Peak Limiter lives in hearth-dsp and is consumed through the submodule.

## 0.7.0-m2 — 2026-11-17

- Added the Bleed Out multiband de-bleed gate module with Profile, Threshold,
  DeBleed and Ghost.
- Added stepped control support to the module faceplates.
- Bleed Out contributes its lookahead latency to the rack's reported latency.
- Filled slots hide the CHOOSE hint.
- Bleed Out lives in hearth-dsp and is consumed through the submodule.

## 0.6.0-m2 — 2026-11-17

- Added the Density harmonic-density module from Mastering Suite.
- Density lives in hearth-dsp 0.4.0 and is consumed through the submodule.

## 0.5.1-m2 — 2026-11-17

- Moved knob labels and values further from the knob body for the larger text.
- Double-clicking a knob resets it to the active module's default value.
- Right-click text entry remains reserved for the full-catalog pass.

## 0.5.0-m2 — 2026-11-17

- Added Gate, Transient, Clip and De-Ess modules.
- Added the DYN browser category.
- Gain reduction is now a horizontal LED meter with 0/3/6/9/12 dB labels.
- Larger, more readable knob labels and values.
- Centered the rack subtitle in the header-to-modules gap.
- Matched the Comp Suite power button exactly.
- Moved the module DSP into hearth-dsp 0.4.0 and consume it as a git submodule.

## 0.4.0-m2 — 2026-11-17

- Added the five Patina colour modules: Valve, Console, Bus, Tape and
  Transformer.
- Single-band colour module with Drive, Character, Tone and Mix.
- Browser COLOUR category and a four-column module grid.
- Added colour modules to the DSP sweep.
- Browser scrolling for catalogs larger than sixteen entries.

## 0.3.0-m2 — 2026-11-17

- Module registry with nine modules: 4K EQ, Hearth EQ, Tilt, Air, 76 Blue,
  76 Black, 2A, 3A and VCA.
- Generic per-slot controls: type, bypass, mix, gain and twelve module-control
  slots. All controls are normalised 0–1 and mapped by the registry.
- Per-slot gain.
- Browser categories: ALL / EQ / COMP.
- Module-specific faceplate colours, labels, defaults and value formatting.
- State format v2 for the generic control layout; older M1 states are rejected.
- Updated DSP, panel, state and metadata tests for the registry.

## 0.2.0-m1 — 2026-11-17

- LV2 plugin and X11/Cairo UI, sharing the CLAP DSP and panel.
- Shared CLAP/LV2 state format with round-trip recall.
- State and automation mapping tests: parameter round-trip, bad/truncated state
  rejection, dirty-flag behaviour and slot/global control mapping.
- LV2 metadata generator and a TTL freshness test.
- CLAP state now uses the shared format.
- Bumped to 0.2.0-m1.

## Unreleased

- Suite Rack is now planned as the flagship “try all my stuff” rack: every
  included Suite family is represented by one or more compact 500-series
  modules, plus new mix-world extras.
- Added the 500-series control rule: one job per module, 3–8 primary controls,
  no deep pages.
- Planned module catalog expanded to EQ, colour, compression, Space, dynamics,
  utility, new extras and JClones ports.
- Common Sense EQ, Amp Suite, Bass Suite and the deep Repair Suite tools are
  explicitly out of scope for the rack.

## 0.1.0-m0 — 2026-11-17

- Six-slot virtual mix rack scaffold.
- Comp Suite-family header with power, preset bar, centered title and utility
  pills.
- Vertical 500-series-style module columns with per-module background and knob colours.
- Module browser with Off / EQ / Comp.
- Slot bypass, slot mix, per-slot compressor GR.
- EQ and Comp DSP modules with serial engine tests and panel tests.
- CLAP wrapper loads and processes in REAPER.
- UI preview renders the rack, compressor row and module browser.
