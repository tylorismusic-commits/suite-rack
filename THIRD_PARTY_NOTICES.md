# Third-party notices

Suite Rack is GPL-3.0-or-later. It contains or derives from the following work.

## JClones JSFX

The JClones-derived modules live in the shared `hearth-dsp` repository:
Molot, Classic Limiter, Tape Head, Tube Driver, DaTube, Fattener, AC-1,
LMC-1, Modern Limiter, Hyrax, Bloom, RS-124, CL-1B, DuTape, VBL, L2 and O3.
They are C++ translations of MIT-licensed JSFX from
[JClones/JSFXClones](https://github.com/JClones/JSFXClones).

```
MIT License

Copyright (c) 2026 JClones

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

The 2A/3A optical side-chain structure was informed by the same project's
`JClones_CA2A.jsfx` (MIT), with the DSP reimplemented against the published
behaviour.

These ports use neutral module names and no original vendor trade dress. The
MIT notice above applies to all of them.

Hybrid EQ and Custom EQ are original implementations inspired by well-known
EQ layouts; no code was copied from those products.

## Fonts

`assets/fonts/Jost-ExtraBold.ttf` is Jost, licensed under the SIL Open Font
License 1.1. The licence text ships beside it as `assets/fonts/OFL.txt`.

## CLAP

`third_party/clap` contains the CLAP headers, MIT licensed.

## hearth-dsp

The shared DSP under `third_party/hearth-dsp` is part of hearth-dsp,
GPL-3.0-or-later, extracted from this project. It includes the ADAA saturation,
biquads, envelopes, true-peak detection, oversampling, the ratio ladder and the
shared processor modules: EQ, compressor (FET/optical/VCA), colour, gate,
transient, clip and de-esser. Suite Rack consumes them as a git submodule. See
`third_party/hearth-dsp/THIRD_PARTY_NOTICES.md` for algorithm provenance.

## EQ Suite models

The eight EQ Suite equaliser models under `src/eqsuite/dsp` are vendored
from the EQ Suite repository (same author, GPL-3.0-or-later) so Suite Rack
uses the exact same DSP as the standalone plugin. The Passive Program model
is a wave-digital-filter port of the published passive program EQ schematic;
its component values, topology and simulation response tables come from the
open-source *EQP-WDF-1A* project by Alberto Barrera (Music Technology Group,
Universitat Pompeu Fabra), GPL-3.0-or-later:
<https://github.com/ABSounds/EQP-WDF-1A>.
