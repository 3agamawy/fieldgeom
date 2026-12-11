---
source_file: "docs/reports/P1.md"
type: "document"
community: "Community 280"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# reports/P1.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/P1.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P1.md) · 64 lines

Recent commits:

- 2026-12-04 · `f0e0731b7` · fg view: a file without a solid is called "no solid", not "failed"
- 2026-12-04 · `a3f262147` · docs: the user's first two STEP files read at GATE S1; they are private
- 2026-12-03 · `5cf86227c` · docs: P1 report, step 1 done, stopped at GATE S1

### Full text

#### P1 report: STEP reader, `fg inspect`, `fg view`

Date: 2026-12-03. Branch `plan/early-viewer-gate`. Every number below was measured on that day on
this machine (Windows 10, MSVC and clang-cl, RelWithDebInfo). Criteria are those of `specs/P1.md`.

##### What exists

- The reader (`src/step`): exchange file, units, geometry, topology, assemblies, census, diagnostics.
- The report (`fg inspect <file> [--json]`): file, units and conversion, counts, bounding box in mm
  per solid and in total, measured tolerance, assembly tree, census, what was not converted.
- The view (`fg view <file>...`): one self-contained page per model under `out/view/`, with an index.
- The engine facade (`fg::api::Engine`): an import is a job with progress and cancel. The tool and the
  tests read models through it.

##### Pass criteria

| # | Criterion | Result |
|---|---|---|
| 1 | Exchange-file parsing | pass |
| 2 | Damaged input: right diagnostic and line; 10,000 corrupted copies | pass: no crash, no hang; 7,443 copies still gave a part, 9,406 reported an error; 2.7 s |
| 3 | Geometry within one unit in the last place | pass, against the generator's own values |
| 4 | mm, inch and metre models agree | pass |
| 5 | Topology: closed, oriented, genus; damaged models report their defect | pass |
| 6 | Assemblies: tree and every transform, both mechanisms | pass |
| 7 | Nothing skipped silently: instances = read + ignored + reported | pass on 38 generated and 37 real files |
| 8 | Measured tolerance equals the constructed displacement | pass |
| 9 | `fg inspect --json` equals the stored report | pass: 38 files, byte for byte, also from the real executable |
| 10 | Determinism | pass: two runs, eight jobs side by side, and both compilers give the same bytes |
| 11 | MSVC and clang-cl: no warnings, all tests | pass: 183 of 183 on each, format check clean. 184 of 184 since 2026-12-04, when one test was added for the wording of the index |
| 12 | Every file under `samples/` loads | pass: 37 files, 0 errors, slowest 0.12 s. Two files of the user's own, added on 2026-12-04, load as well: 0 errors |

Largest file (`nist_ftc_09_asme1_ap242-e1.stp`, 5.83 MB): `fg inspect --json` takes 129 ms for the
whole program (best of 5) and 24.1 MB peak memory.

##### The public files (33 NIST, 4 STEPcode)

- 42 solids, all closed. 7,987 faces, 19,265 edges. Every edge was drawn: 0 left out.
- Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline.
- Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1.2% ellipse.
- 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge.
  22 of the 37 files have such edges. In two files they are the majority: `dm1-id-214.stp` (all 24
  faces) and `as1-oc-214.stp` (28 of 53), where the exporter wrote cylinders as B-splines.
- Views: 6 loaded fully, 30 partly, 1 has no solid (`nist_ftc_08_asme1_ap242-e1-tg.stp` holds
  tessellated geometry only; the index calls it "no solid" since 2026-12-04 and called it "failed"
  before). "Partly" means the solid is complete and other content was reported
  and not converted: tessellated annotation geometry, sets of curves, surface models, supplemental
  geometry. The index page names it per file.
- One reader fault was found on these files and fixed: a saved view that shows the part through a
  mapped item was read as an assembly placement.

##### Not verified, and known limits

- No independent reader checked these results. Shapes and sizes of the real files were looked at in
  the view (three files by me); the numbers in them have no second source yet.
- The implied knots of uniform, quasi-uniform and Bezier curves follow my reading of the format: the
  public schema files do not contain the rule. 31 such curves occur in the samples (one file).
- B-spline edges are drawn and measured within a chord tolerance that is checked at three places per
  piece: a measurement, not a proof. Degree above 32 is not drawn (none occurred).
- A bounding box holds vertices and edges only. Where a sphere, a torus or a freeform face bulges
  beyond its edges the box is too small; the report counts those faces.
- B-spline surfaces are not read: gaps along them are not measured (the report counts the uses).
- Placements by `CARTESIAN_TRANSFORMATION_OPERATOR` are reported, not applied (none occurred).
- The reader runs on one thread. File paths with characters outside ASCII are untested on Windows.
- The view was checked in headless Edge only (page status and screenshots), not in other browsers.
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[Current state step 1 is done, stopped at GATE S1]] - `references` [EXTRACTED]
- [[Largest file (5.83 MB) fg inspect --json takes 129 ms and 24.1 MB of peak memory]] - `references` [EXTRACTED]
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `references` [EXTRACTED]
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [INFERRED]
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - `references` [EXTRACTED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [EXTRACTED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280