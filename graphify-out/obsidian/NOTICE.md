---
source_file: "tests/data/oracle/NOTICE.md"
type: "document"
community: "Community 270"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_270
---

# NOTICE.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/data/oracle/NOTICE.md](vscode://file/C:/Users/3agamawy/fieldgeom/tests/data/oracle/NOTICE.md) · 47 lines

Recent commits:

- 2026-12-05 · `985b8e19a` · tests: the outside check, volumes of thirteen SolidCraft reference parts

### Full text

#### Where these reference parts come from

The thirteen parts in this folder, and the volume and bounding box expected of each in
`tests/oracle_test.cpp`, are taken from the reference tests of SolidCraft:

- project: https://github.com/tangency-labs/solidcraft
- files: `tests/oracle/<case>/expected.json` (the numbers) and `recipe.json` (what the part is)
- read at commit `7acdfadbe1f7a84c82a751a8d5e19bec89a08157` on 2026-12-05
- cases: 01, 02, 03, 10, 11, 12, 13, 14, 15, 18, 38, 40, 43, under their names there

What was taken: which part each case is (its sizes and positions), and its `volume_mm3` and
`bbox`. Every one of these thirteen is marked there as `"source": "analytic"`: the numbers were
worked out by hand from the formulas their `method` field gives.

What was not taken: their recipe format, their code, and their other data. The shape files here
were written by fieldgeom from parts built again in `tests/oracle_test.cpp` out of this engine's
own primitives. Where a face of a cutting tool would lie in a face of the part, the tool here
reaches 1 mm beyond, which leaves the solid the same.

SolidCraft is licensed "MIT OR Apache-2.0". It is used here under the MIT licence:

```
MIT License

Copyright (c) 2026 SolidCraft contributors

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

The name "SolidCraft" and its artwork are not covered by that licence and are not used here
beyond naming the source.
<!-- context:end -->

## Connections
- [[Not taken from SolidCraft its recipe format, its code and its other data; the shape files are written by fieldgeom from parts built again out of its own primitives]] - `references` [EXTRACTED]
- [[SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered]] - `references` [EXTRACTED]
- [[The thirteen reference parts and their expected volumes and boxes come from SolidCraft's testsoracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there]] - `references` [EXTRACTED]
- [[Where these reference parts come from]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_270