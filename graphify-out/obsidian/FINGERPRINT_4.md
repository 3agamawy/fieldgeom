---
source_file: "docs/reports/FINGERPRINT.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# FINGERPRINT.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/FINGERPRINT.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FINGERPRINT.md) · 105 lines

Recent commits:

- 2026-12-09 · `9511bdf3d` · The fingerprint covers freeform faces (viewer fixes, item 6)
- 2026-12-07 · `9b2e88876` · Docs: the formula of a design, and what is set aside for later
- 2026-12-07 · `bd8d11b17` · Docs: the fingerprint, its four marks and what was measured

### Full text

#### The fingerprint of a part

Built 2026-12-07 (`DECISIONS.md`, U30, U31 and G21 to G24). Every solid of a STEP file gives two
things: the **equation** of its field, written in a frame that the part itself gives, and a short
**code** made from all its numbers.

```
fg fingerprint part.stp              the code of every solid
fg fingerprint part.stp --equation   and the equation
fg fingerprint part.stp --check      moves it five times, and checks the equation at 200 points
```

A cylinder with a slanted cut, without the lines that explain the formulas:

```
code FG1-647f9b5b-40d1897e-e713aeda-0f2426a4
status complete
V1 = (8, 0, 10)
V2 = (8, 0, -6.269539)
E1 = circle o=(0, 0, 10) z=(0, 0, -1) r=8 V1 V1
E2 = line V1 V2
E3 = ellipse o=(0, 0, -10) x=(0.906307787, 0, 0.422618262) z=(0.422618262, 0, -0.906307787) a=8.827023 b=8 V2 V2
F1 = + plane n=(0, 0, 1) d=10 : -E1
F2 = + cylinder o=(0, 0, 10) z=(0, 0, -1) r=8 : E1 E2 -E3 -E2
F3 = + plane n=(0.422618262, 0, -0.906307787) d=9.063078 : E3
shell = F1 F2 F3
```

##### The four marks

| Mark | Result |
|---|---|
| 1. Moved or turned, a part keeps its fingerprint | **Pass.** 380 moves of 19 test parts, up to 1 m along each axis: always the same code |
| 2. A change of 0.001 mm gives another one, and so does a mirrored part | **Pass.** 288 changes of 0.001 mm, none missed. A part that is its own mirror image keeps its code: it is the same part |
| 3. The equation gives the engine's distances within 0.001 mm | **Pass.** 19,000 points of the test parts, largest difference 0.0000012 mm. On public parts 0.000073 mm |
| 4. A part with faces that have no equation is marked | **Pass.** `FG1-PART-` in the code, `INCOMPLETE` and what is missing, exit code 2 |

**Freeform faces (2026-12-09, `plans/VIEWER_FIXES.md` item 6).** B-spline surfaces, surfaces of
revolution and surfaces of extrusion are in the equation (`bspline degrees=(..) rows=.. knots_u=..
knots_v=.. weights=.. points=..`, `revolution o=.. z=.. curve=..`, `extrusion z=.. curve=..`) and in
the code, so a part with them gets a full `FG1-` code. The curve a face sweeps is counted in a frame
that goes with it: where round its axis, or where along its way, the file put it does not change
the code. On the first 10 public parts with freeform faces (BenchCAD, in name order; 484 files read,
14 solids with freeform faces, all 14 complete): 200 moves, none with another code; 256 control
points moved by 0.001 mm, none missed; the equation read back gives the engine's distances inside
both stated bounds (and 0.000001 mm more, the precision of the text) at 10,000 points, largest
difference of the middles 0.000342 mm. Read back and coded again, 4 of the 10 give the same code:
the text rounds places to 0.000001 mm, and a control point near the middle between two steps of the
code goes to the other one. Mark 4 now uses parts whose faces truly have no equation (a B-spline
curve without points, one with a negative weight, a missing face).

**157 public files with `--check`:** 180 solids, 160 complete, 20 incomplete, none failed. The
slowest file took 0.7 s.

**745 pairs of the BenchCAD edit set**, each a part before and after an edit, both written by Open
CASCADE. In 98 the edit turns the whole part, and all 98 keep their code. In the other 647 the part
itself changes, and all 647 get another one. One of them is a coil spring mirrored into a left-hand
one. Both compilers pass 394 of 394 tests.

**Numbers that were rounded**, as when another program moves a part and saves it again. Positions
of the 19 test parts in 380 places:

| Rounded to | Same code |
|---|---|
| 0.000001 mm or finer | 380 of 380 |
| 0.00001 mm | 319 of 380 |

##### Parts designed here: one formula

A shape file is a field from the start, so nothing has to be worked out (U32). `fg fingerprint
part.shape.json --equation` prints it, and `fg view` shows it. A block with a hole:

```
f(x, y, z) =
  max(  # block with hole
    max(abs(x) - 20, abs(y) - 15, abs(z) - 6),  # block
    -max(sqrt(x^2 + y^2) - 5, abs(z) - 10)  # drill
  )
```

Below 0 inside, 0 on the surface, above 0 outside. Measured on five designs, one of them with every
kind of piece that has a formula:

| What | Result |
|---|---|
| Moved or turned | 500 of 500: the same code, and the same formula when the whole part is moved |
| A number 0.001 mm larger or smaller | 364 of 364: another code |
| The text of the formula against the engine | the same side at 17,098 points, and at 35,635 points 0.001 mm from the surface |

Its distances can be too small, never too large. So can the engine's own for a design, and it marks
them as a bound. A milled test part, built both ways, at 20,000 points against the exact
distances of its STEP file: the formula was right at 11,015 and the engine on the design at 17,065.
Both were too small by up to 6.3 and 5.8 mm at the rest, and had the right side at all. The code is that of the design: the same shape made
another way, or saved as STEP, has another one. A cone that is grown or shrunk has no formula yet.

##### What it does not do

- The same shape with its faces cut up in another way gets another code. Two CAD systems may do
  that: not tried, for want of one part saved by two of them.
- Rounding can always put a number on the other side of a step. The table above is a measured
  share, on small parts, and no promise.
- A change inside a face that has no equation is not seen. That is what `PART` in the code says.
- A STEP file with several solids gives one for each, and none for how they stand to each other.
- A STEP file does not give one formula yet, only the list of its faces, edges and corners.
- The equation is checked with the engine's own code, which gets nothing but the text.
<!-- context:end -->

## Connections
- [[ROADMAP]] - `references` [EXTRACTED]
- [[The fingerprint of a part]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84