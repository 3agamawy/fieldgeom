---
source_file: "docs/specs/STEPS_23_24.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# Steps #23 and #24: draft pass marks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEPS_23_24|docs/specs/STEPS_23_24.md]]
> **Steps #23 and #24: draft pass marks**
>
> **Status: a draft, not confirmed.** The owner added both steps to Phase 1.5 on 2026-12-11
> ([[ROADMAP|ROADMAP.md]]; `DECISIONS.md`, U47). Both are **Planned / Roadmap (Modelled, not yet
> measured)**. Neither starts before Gate 1 is passed and the marks below are confirmed. The marks
> get their numbers when they are confirmed.
>
> **Sign convention: NEGATIVE inside (union = min). Units: millimetres.**
>
> Rules for both steps:
>
> - **Implemented & Measured** and **Planned / Roadmap (Modelled, not yet measured)** are kept
>   apart, in every document.
> - `DECISIONS.md`, U39 and X1 to X8, stand as they are. No B-rep modelling kernel is built. The
>   STEP file is never changed or written. Ambiguous topology is reported and never repaired in
>   silence.
> - None of the three surface paths is overwritten or removed: today's checked triangles, and Plan
>   A (direct field) and Plan B (3D witness cache) of step #8 (`DECISIONS.md`, U41).
> - Recognition and edits live in the engine and behind its service. The web viewer is a client and
>   holds no rule of its own.
> - The float64 reference on the processor comes first. An answer of the GPU must lie within its
>   stated bound of it.
>
> **#23. Round features recognised on an imported part**
>
> **What it does.** From the faces of an imported STEP solid it finds round holes, bores and conical
> features such as countersinks, and reports each as a feature of the feature layer of P2: kind,
> named faces, axis, diameters, depth, through or blind. `fg features`, the C++ and Python API and
> the service give the same list.
>
> **Void against material.** A cylinder or cone is a hole wall when the material lies outside it,
> and the side of a boss, pin or spigot when the material lies inside. The side comes from the
> orientation of the face in the file, checked against the sign of the field on both sides. Circular
> rims alone decide nothing. A round surface that the file splits into several faces is put together
> by axis and radius, and every piece is judged by the same orientation and sign.
>
> **The three states.**
>
> | State | Meaning | Examples |
> |---|---|---|
> | `recognized` | Every rule of the kind was checked and holds | a clean through hole, a blind hole with a flat floor, a countersunk hole |
> | `ambiguous` | It is a round feature, but more than one reading fits, or it meets something else | cross-holes that cut each other; a wall that does not go all the way round; a feature that reaches an outer boundary or a neighbouring feature |
> | `unsupported` | It is seen, and this step does not handle it | a stepped or conical floor; a round face on a freeform neighbour |
>
> Every `ambiguous` and `unsupported` answer says why.
>
> **Draft marks.**
>
> | Draft mark | What is measured | Pass |
> |---|---|---|
> | 23a. Recognition accuracy | Precision and recall of `recognized` features on the public STEP files of NIST, STEPcode, SolidCraft and BenchCAD (`tools/fetch_test_corpora.ps1`) | values to be set with the owner |
> | 23b. False positives | Bosses, pins, spigots and pieces of split faces reported as a `recognized` hole, on the same files | 0 |
> | 23c. The states | Each case of the table above that a test part holds is reported as `ambiguous` or `unsupported` with its reason | every case, and none as `recognized` |
> | 23d. One answer | The lists from `fg features`, the API and the service for the same file | equal |
>
> **#24. Edits of a recognised feature as field operations, with undo**
>
> **What it does.** On a `recognized` feature: a new radius or diameter, a new centre or axis, and
> removal (a clean through hole is plugged, and a recognised pocket where that is unambiguous). The
> imported solid stays one unchanged leaf of the field graph. A removal fills the feature, a new
>
> *… 49 more lines in the source.*

Open in VS Code: [docs/specs/STEPS_23_24.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEPS_23_24.md:1)
<!-- context:end -->

## Connections
- [[23. Round features recognised on an imported part]] - `contains` [EXTRACTED]
- [[24. Edits of a recognised feature as field operations, with undo]] - `contains` [EXTRACTED]
- [[Open with the owner, before either step starts]] - `contains` [EXTRACTED]
- [[STEPS_23_24]] - `contains` [EXTRACTED]
- [[What exists today]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84