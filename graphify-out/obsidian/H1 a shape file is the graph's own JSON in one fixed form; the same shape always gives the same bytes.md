---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 237"
location: "L168"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_237
---

# H1: a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F1 | **A bound-only face is kept as one box. For a B-spline surface it is the box of its control points, and the surface's numbers are not validated before P5** | A lower bound that holds today. P5 replaces the box by the evaluated face | Cheap |
> | F2 | **A face on a surface of revolution or of extrusion gets no box. Its solid then has no answer anywhere, and `face_set.unbounded` says so** | A box that is too small would certify wrong answers. The profile code these surfaces need comes with P5 or C1 | Cheap |
> | F3 | **A solid names itself by a content id: the SHA-256 of a canonical dump of everything its answers depend on, the measured tolerance included.** The `FaceSet` node refers to the solid by it | S9. The same solid is the same resource wherever it comes from, and a change of the geometry is a change of the id | Moderate: saved projects will hold these ids |
> | F4 | **`PatchId.face` of an imported solid is the index of the face in the part's model** | One number for every solid and every use of the part, and it leads straight to the STEP entity | Moderate: selections will hold it |
> | F5 | **A cone face that holds its apex with no vertex or edge there reaches the apex: its box takes the apex in, and so does the box `fg inspect` reports** | Found by the check against real files. Before, such a cone was answered wrongly and certified | Cheap |
> | F6 | **Inside or outside by rays: six fixed directions, and a ray is given up when it crosses a face's surface within `4 x tau` of the face's edges, on the face or beside it** | In a file with gaps a ray that close to an edge may pass both faces or neither. Found by the check against real files. A known limit is in `OPEN_QUESTIONS.md`, A6 | Cheap |
> | F7 | **An import becomes one field (`api::Scene`): one `FaceSet` node per solid, a part is the union of its solids, a component the union of its part and one `Transform` per child occurrence over the child's shared node, the root the union of the root components** | The graph is the model. A part used many times is stored once | Moderate |
> | F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |
> | F9 | **Jobs are typed: `ImportJob`, `LoadJob` and `EvalJob` each give their own result, and only after success. The facade is interface 0.2.0.** A batch is evaluated in pieces of 1,024 points per worker and cancelled between pieces | A caller cannot read a result of the wrong kind or of a job that did not succeed. The samples do not depend on the number of threads (tested) | Cheap |
> | F10 | **Queries take the compiled program, not a scene object** | There is no spatial index before P3, so a scene would only wrap the program. `ARCHITECTURE.md`, section 10, says where it returns | Cheap |
> | F11 | **`closest_point` gives a point only where the witness check certifies it** | The search that finds it elsewhere is not built. A point that is not certified would be a guess | Cheap |
> | F12 | **`fg probe` prints the value with the fewest digits that give the same number back, the side, the error bound, the status, the gradient, the part, the face and the occurrence. The closest point is given for a single point only. Exit code 2 when the model has errors or no field** | The same numbers a test compares. A list of points stays one line each | Cheap |
> | F13 | **Slices in `fg view`: 5 planes per axis by default (`--slices`, 0 to 25), 81 samples on the longer side, reaching 15% beyond the model. Values are stored exactly (float64), error bounds as float32 rounded up** | A sample on the page must be the probe at its point, bit for bit. A bound rounded up never claims more than the engine does. Pages are about 1.4 to 1.9 MB | Cheap |
> | F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |
> | F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |
> | F16 | **The Python bindings (P2 criterion 19) are not built in step 2** | `COST_PLAN.md`, "Slimmed P2". They wait until you say go | Cheap |
> | F17 | **The test on real files reads at most 100 files of each top folder in the quick run, evenly spaced through the sorted names, and all of them with `FG_TEST_TIER=full`. A file where the two signs disagree gives one failure with its count** | A large public set (the BenchCAD edit set, 1,496 files) took 38 s in every run, and its first bad file hid two others behind the limit of ten failures. …
> | F18 | **The view page draws a distance only between four certified samples. Elsewhere the slice is chequered, the legend counts those samples, and the read-out under the pointer calls the number a guess.** The colour scale is set by certified values alone | You saw it on your own parts on 2026-12-06: where the engine's status was "unknown", the page painted the engine's guess in the colours of a …

Open in VS Code: [docs/DECISIONS.md:169](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:169)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[to_json()_1]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_237