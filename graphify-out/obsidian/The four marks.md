---
source_file: "docs/reports/FINGERPRINT.md"
type: "document"
community: "Community 229"
location: "L29"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_229
---

# The four marks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FINGERPRINT_4|docs/reports/FINGERPRINT.md]] › The fingerprint of a part
> **The four marks**
>
> | Mark | Result |
> |---|---|
> | 1. Moved or turned, a part keeps its fingerprint | **Pass.** 380 moves of 19 test parts, up to 1 m along each axis: always the same code |
> | 2. A change of 0.001 mm gives another one, and so does a mirrored part | **Pass.** 288 changes of 0.001 mm, none missed. A part that is its own mirror image keeps its code: it is the same part |
> | 3. The equation gives the engine's distances within 0.001 mm | **Pass.** 19,000 points of the test parts, largest difference 0.0000012 mm. On public parts 0.000073 mm |
> | 4. A part with faces that have no equation is marked | **Pass.** `FG1-PART-` in the code, `INCOMPLETE` and what is missing, exit code 2 |
>
> **Freeform faces (2026-12-09, `plans/VIEWER_FIXES.md` item 6).** B-spline surfaces, surfaces of
> revolution and surfaces of extrusion are in the equation (`bspline degrees=(..) rows=.. knots_u=..
> knots_v=.. weights=.. points=..`, `revolution o=.. z=.. curve=..`, `extrusion z=.. curve=..`) and in
> the code, so a part with them gets a full `FG1-` code. The curve a face sweeps is counted in a frame
> that goes with it: where round its axis, or where along its way, the file put it does not change
> the code. On the first 10 public parts with freeform faces (BenchCAD, in name order; 484 files read,
> 14 solids with freeform faces, all 14 complete): 200 moves, none with another code; 256 control
> points moved by 0.001 mm, none missed; the equation read back gives the engine's distances inside
> both stated bounds (and 0.000001 mm more, the precision of the text) at 10,000 points, largest
> difference of the middles 0.000342 mm. Read back and coded again, 4 of the 10 give the same code:
> the text rounds places to 0.000001 mm, and a control point near the middle between two steps of the
> code goes to the other one. Mark 4 now uses parts whose faces truly have no equation (a B-spline
> curve without points, one with a negative weight, a missing face).
>
> **157 public files with `--check`:** 180 solids, 160 complete, 20 incomplete, none failed. The
> slowest file took 0.7 s.
>
> **745 pairs of the BenchCAD edit set**, each a part before and after an edit, both written by Open
> CASCADE. In 98 the edit turns the whole part, and all 98 keep their code. In the other 647 the part
> itself changes, and all 647 get another one. One of them is a coil spring mirrored into a left-hand
> one. Both compilers pass 394 of 394 tests.
>
> **Numbers that were rounded**, as when another program moves a part and saves it again. Positions
> of the 19 test parts in 380 places:
>
> | Rounded to | Same code |
> |---|---|
> | 0.000001 mm or finer | 380 of 380 |
> | 0.00001 mm | 319 of 380 |
>

Open in VS Code: [docs/reports/FINGERPRINT.md:29](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FINGERPRINT.md:29)
<!-- context:end -->

## Connections
- [[The fingerprint of a part]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_229