---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L56"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# All steps in order

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **All steps in order**
>
> "Built today" is short for **Implemented & Measured**. The figures are under each step.
>
> | Step | What it delivers | Status |
> |---|---|---|
> | **Phase 1** | **STEP in, distance-field engine, see it** | **in progress** |
> | P0 | Repository, build, test runner, benchmark harness | done |
> | P1 | STEP reader, with a first view | done, 2026-12-03 |
> | Gate S1 | The owner checks the views and the sample files | passed, 2026-12-05 |
> | P2 | B-rep to field: the float64 reference, with slices | done, 2026-12-05 and 2026-12-06 |
> | View | The view, finished | done, 2026-12-06 |
> | P3 | GPU evaluation: the speed check, then the engine on the GPU | done, 2026-12-07 and 2026-12-08 |
> | P5 | Freeform faces, on the processor and on the GPU | done, 2026-12-08 and 2026-12-09 |
> | P4 | The web viewer | built, marks measured on 2026-12-10. The owner's own check is to come |
> | P6 | Hardening on real files | run on 2026-12-09 and 2026-12-10. Two of seven items are open |
> | #1 | Face ID and tool-role provenance record | done, 2026-12-10: one record of 64 bits on every answer, marks 60 to 65 pass. The owner kept the 64 bits for now (U46) |
> | #2 | Local-frame float32 precision guard | done, 2026-12-10: checked 2,000 mm from the origin, 0 of 46,000 points outside the bound. The engine needed no change |
> | #3 | Directed rounding behind a trait, and Linux CI | built, 2026-12-10: marks 70 to 73 pass on the processor and on the GPU. The Linux build ran on GitHub on 2026-12-11: 551 of 551 tests (mark 74) |
> | #4 | Seam-free canonical primitives | done, 2026-12-10: marks 75 to 77 pass. The answers had no seam. The equation text of a design had one, and it is fixed |
> | #5 | `.shape.json` frozen as a wire format | done, 2026-12-10: `schema_version` 1, a published schema, marks 78 to 82 pass. What the format promises waits for the owner at Gate 1 (U44) |
> | #20, first part | Shapes written in Python, saved as `.shape.json` | done, 2026-12-10: `python/fieldgeom/shapes.py`, marks 83 to 87 pass. The rest of #20 stays in Phase 3 |
> | #6 | Field certification apart from process data and motion | done, 2026-12-10: marks 88 to 90 pass. The build check holds the names `process` and `motion`, and no engine code had to change |
> | #7 | Onboarding and reproducibility | done, 2026-12-10, without a licence, which the owner dropped (U45): marks 91 to 93 pass |
> | Gate 1 | The owner's review of Phase 1 | reached on 2026-12-10. On 2026-12-11 the owner ordered Phase 1.5 built, which is read as the gate passed (U51) |
> | **Phase 1.5** | **Three surface paths side by side, inspection and DFM** | **built, 2026-12-11: marks 94 to 141. The marks wait for the owner's review (U51)** |
> | #8 | Three surface paths side by side: today's checked triangles, Plan A and Plan B | built, 2026-12-11: all three are requests of one engine and a switch in the page, marks 94 to 100 pass, and marks 101 and 102 are measured side by side. No path is removed. The targets are open with the owner |
> | #9 | Scan read-outs by status, coverage per face | built, 2026-12-11: marks 103 to 106 pass. Certified apart from bound-only, and coverage from each face to the scan, with faces at 0% flagged |
> | #10 | Curvature on the winning leaf, crease checks by Face ID | built, 2026-12-11: marks 107 to 111 pass. Closed forms to 1.9e-16, the local evaluation to 1.2e-8, creases by record |
> | #11 | Relations between bodies, DFM queries | built, 2026-12-11: marks 112 to 117 pass. Clearance and interference, wall thickness, corner radius against a tool, reach from a direction. Geometry only |
> | #12 | Dual contouring with sharp edges from Face IDs | built, 2026-12-11: marks 118 to 121 pass. `fg mesh` puts its corners on the edges where two records meet. The display mesh is untouched |
> | #23 | Round features recognised on an imported part: holes, bores and cones | built, 2026-12-11: marks 122 to 125, with two stated gaps (no test part for a bore next to a rim and a ring of holes; the true feature lists of the public files are open) |
> | #24 | Edits of a recognised feature as field operations, with undo: resize, move, remove | built, 2026-12-11: marks 126 to 130 pass. An edit joins a plug on and takes a cutter away. The STEP file is never written |
> | #25 | Viewer and service surface for the engine controls that exist: sizes, features with their state, undo and redo, the provenance record, the fingerprint check, datums and notes | built, 2026-12-11: marks 131 to 134 |
> | #26 | Warm re-evaluation in place when a parameter changes | built, 2026-12-11: marks 135 to 137. A change of sizes through the service took 0.0011 s against 0.053 s for the same file opened cold |
> | #27 | A "dirty, re-check needed" mark on earlier results after an edit | built, 2026-12-11: marks 138 to 141 pass. A result stays marked after an undo (U50) |
> | **Phase 2** | **Cuts, and CAM for the shop floor** | **started on 2026-12-11 on the owner's order (U57). Milestone 1 of 4 is built: marks 146 to 167, accepted by the owner on 2026-12-11 (U59). Milestone 2 is started** |
> | #31 | Stock state during sweeps and cuts, with exact against lower-bound status kept honest | built, 2026-12-11 (milestone 1): marks 153 to 158 pass. The stock is a starting shape minus its sweeps, with a state after every move. In the air an answer is exact only with a witness |
> | #32 | Frames of several bodies: explicit transforms and precision rules from machine zero to the tool | built, 2026-12-11 (milestone 1): marks 159 to 163 pass. A setup 1,000,000 mm from machine zero, turned and tilted, gives the answers of the one at machine zero within its bounds. Mixed frames are refused by name |
> | #33 | Limits of memory and time: large parts and heavy sweeps are tiled or fall back, and say so | built as a layer over any evaluator, 2026-12-11 (milestone 1): marks 164 to 167 pass, with a stand-in for the GPU. Not wired into the service, and no sweep runs on the GPU before C2 |
> | C1 | Cusp test and the tool-sweep tests | built, 2026-12-11 (milestone 1): marks 146 to 152 pass on the float64 reference. The cusp height is enclosed with a half-width of 4.7e-10 mm. The mark for the GPU moves to C2 |
> | C2 | Guaranteed interval culling for tool sweeps, 500,000 cutter locations | started, 2026-12-11: milestone 2. Marks 168 to 175, accepted by the owner as written (U59), in [[C2\|specs/C2.md]]. Nothing of it is measured yet |
> | #34 | Requirements as code: a design carries its requirements, and one call of the engine answers each with yes, no or cannot say | planned: first in milestone 3 (U58). Built today: the checks of #11, many versions of a design in one call, and limits answered only where proven |
> | #21, first part | Derivatives of a check by each named size, carried forward through the tree | planned: milestone 3, after #34 (U58). Moved up from Phase 4. Built today: the gradient in space on every answer. No derivative by a size |
> | #35 | Fillet, chamfer and shell as exact features of a design | planned: milestone 3 (U58). A slice of M7 moved up. Built today: rounded shapes by `offset`, which are bound-only in most places and slow |
> | #20, second part | An authoring vocabulary in the style language models write most, over the same shape file | planned: milestone 3, after #35 (U58). Moved up from Phase 3. Built today: `shapes.py` (#20, first part) |
> | C3 | Cut playback, 3-axis and 3+2 | planned: milestone 3. The spec with draft marks is written ([[C3\|specs/C3.md]]). B10 was answered on 2026-12-11, and the first G-code is that of the Mazatrol 640M control (U59) |
> | C4 | Simple toolpath generators | planned: milestone 3 |
> | #15 | Cutter offsets by support functions | planned: milestone 3 |
> | #16 | Integrals with bounds, and cutter engagement from 1D rays and arcs | planned: milestone 3. Named again by the owner on 2026-12-11 (U56) |
> | #29 | A trigonometry of the engine's own: the same bits and the same fingerprint on every operating system | planned: milestone 3 (U55). Today: 2 of 32 stored results have bits of their own on Linux |
> | #30 | One panel for both kinds of part: an imported part lists the sizes of its recognised features as a design does | planned: milestone 3 (U55). Built today: named sizes on a design, and resize, move and remove on an import, in two panels |
> | Gate G1 | Thesis check: the GPU against the processor at equal error | planned. The work stops and reports before milestone 4, where the owner confirms the gate (U57) |
> | #13 | Calibrated tool twin with two envelopes | planned: milestone 4, late in the phase by the owner's word (U57). Built today: nominal tools whose numbers are intervals and whose stages name their zone, so that a measured tool is the same thing with wider intervals |
> | #14 | G-code certifier before cycle start | planned: milestone 4 |
> | #17 | Tools that do not spin, and force per flute | planned. Not named in the owner's order of milestones: it stands after #14 |
> | **Phase 3** | **Deeper engine** | **planned** |
> | M4 | Continuous 5-axis swept volumes | planned |
> | #18 | Interval gradients | planned. Built today: value ranges over boxes |
> | #19 | Exact distance through Boolean cuts | planned. Built today: exact for designs without offsets, by a table of faces and edges |
>
> *… 18 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:56](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:56)
<!-- context:end -->

## Connections
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292