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

# STEPS_23_24.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/STEPS_23_24.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEPS_23_24.md) · 111 lines

Recent commits:

- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

### Full text

#### Steps #23 and #24: draft pass marks

**Status: taken over by [[specsPHASE_1_5|PHASE_1_5.md]].** The owner added both steps to Phase 1.5
on 2026-12-11 ([[ROADMAP|ROADMAP.md]]; `DECISIONS.md`, U47) and ordered them built the same
day (U51). The marks of this draft became marks 122 to 130 there, with the writer's choices for
the five open questions, and the results are in
[[reportsPHASE_1_5|reports/PHASE_1_5.md]]. This page is kept as the draft it was: what it
calls planned below was written before the steps were built.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

Rules for both steps:

- **Implemented & Measured** and **Planned / Roadmap (Modelled, not yet measured)** are kept
  apart, in every document.
- `DECISIONS.md`, U39 and X1 to X8, stand as they are. No B-rep modelling kernel is built. The
  STEP file is never changed or written. Ambiguous topology is reported and never repaired in
  silence.
- None of the three surface paths is overwritten or removed: today's checked triangles, and Plan
  A (direct field) and Plan B (3D witness cache) of step #8 (`DECISIONS.md`, U41).
- Recognition and edits live in the engine and behind its service. The web viewer is a client and
  holds no rule of its own.
- The float64 reference on the processor comes first. An answer of the GPU must lie within its
  stated bound of it.

##### #23. Round features recognised on an imported part

**What it does.** From the faces of an imported STEP solid it finds round holes, bores and conical
features such as countersinks, and reports each as a feature of the feature layer of P2: kind,
named faces, axis, diameters, depth, through or blind. `fg features`, the C++ and Python API and
the service give the same list.

**Void against material.** A cylinder or cone is a hole wall when the material lies outside it,
and the side of a boss, pin or spigot when the material lies inside. The side comes from the
orientation of the face in the file, checked against the sign of the field on both sides. Circular
rims alone decide nothing. A round surface that the file splits into several faces is put together
by axis and radius, and every piece is judged by the same orientation and sign.

**The three states.**

| State | Meaning | Examples |
|---|---|---|
| `recognized` | Every rule of the kind was checked and holds | a clean through hole, a blind hole with a flat floor, a countersunk hole |
| `ambiguous` | It is a round feature, but more than one reading fits, or it meets something else | cross-holes that cut each other; a wall that does not go all the way round; a feature that reaches an outer boundary or a neighbouring feature |
| `unsupported` | It is seen, and this step does not handle it | a stepped or conical floor; a round face on a freeform neighbour |

Every `ambiguous` and `unsupported` answer says why.

**Draft marks.**

| Draft mark | What is measured | Pass |
|---|---|---|
| 23a. Recognition accuracy | Precision and recall of `recognized` features on the public STEP files of NIST, STEPcode, SolidCraft and BenchCAD (`tools/fetch_test_corpora.ps1`) | values to be set with the owner |
| 23b. False positives | Bosses, pins, spigots and pieces of split faces reported as a `recognized` hole, on the same files | 0 |
| 23c. The states | Each case of the table above that a test part holds is reported as `ambiguous` or `unsupported` with its reason | every case, and none as `recognized` |
| 23d. One answer | The lists from `fg features`, the API and the service for the same file | equal |

##### #24. Edits of a recognised feature as field operations, with undo

**What it does.** On a `recognized` feature: a new radius or diameter, a new centre or axis, and
removal (a clean through hole is plugged, and a recognised pocket where that is unambiguous). The
imported solid stays one unchanged leaf of the field graph. A removal fills the feature, a new
size or place fills it and cuts it again. Each edit is one command of the history of P2, with undo
and redo. An edit of an `ambiguous` or `unsupported` feature is refused with the reason.

**States after an edit.** `ok`, `changed`, `broken`, and `ambiguous` with a boundary reason when
the new size or place reaches an outer boundary or a neighbouring feature. Every neighbour that an
edit touches is named in the answer. Nothing is altered or deleted without being reported.

**Bound honesty.** Near an edited cut an answer is `certified` only where the distance is proven
within its bound. Elsewhere it is a lower bound, is labelled as one, and its region is reported
with the edit. The exact distance through cuts is step #19 and is not promised here.

**Provenance.** A face made by an edit carries a `PatchId` that names the edit and the feature it
came from. An untouched face keeps its record bit for bit. An undo gives every record back.

**Draft marks.**

| Draft mark | What is measured | Pass |
|---|---|---|
| 24a. Distances near edits | Points near an edited feature, against the same part written as a design with the new size: points outside the stated error bound | 0 |
| 24b. Labels | Answers labelled `certified` where the distance is only a lower bound | 0 |
| 24c. Provenance | `PatchId` of sampled faces after resize, move and remove: edited faces name their edit, untouched faces are unchanged | every sampled face |
| 24d. States | The state of every feature (`ok`, `changed`, `broken`, `ambiguous`) after resize, move and remove, with the cases that reach a neighbour or an outer boundary | as expected, every case |
| 24e. Undo | After each edit is undone: the fingerprint of the part and the records of its faces | as before the edit |

##### Open with the owner, before either step starts

1. **The truth for 23a and 23b.** Where the true list of features of each counted file comes
   from: test parts with known features from our own generator, a subset of the public files
   labelled by hand, or the design programs that come with BenchCAD (read, never run).
2. **The values for 23a.** What precision and recall must reach.
3. **An edit that reaches a neighbour.** Refused, or applied and reported.
4. **Saving an edited part.** As a shape file that names the imported solid. The format can name
   one already (`SHAPE_FORMAT.md`); opening such a file with its solid is not built.
5. **The width of the provenance record** (`DECISIONS.md`, U46). An edit on an imported part is
   the first use of the record's edit and parent fields on real faces.

##### What exists today

**Implemented & Measured.** The faces of an imported part with their surfaces, edges and
neighbours (`reports/VIEWER_FIXES.md`, item 10). For designs: named sizes, edit commands with undo
and redo, and a state for every declared feature (`reports/P2.md`, criteria 25 to 29). On an
imported part `fg features` recognises nothing (`tests/data/step/bracket.stp`, 2026-12-11: 13 of
13 faces in no feature).

**Tried by hand on 2026-12-11, not a test of the repository.** On a designed plate with eight
declared features: a hole moved across the edge of the plate is reported `changed`, and a hole
moved into the bore is reported `broken`. A bore widened into a neighbouring boss changes no
state, because a neighbour is judged only by the rules of its own kind. That is the gap the
boundary reasons of #24 close.
<!-- context:end -->

## Connections
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Steps 23 and 24 draft pass marks]] - `contains` [EXTRACTED]
- [[reportsPHASE_1_5]] - `references` [EXTRACTED]
- [[specsPHASE_1_5]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84