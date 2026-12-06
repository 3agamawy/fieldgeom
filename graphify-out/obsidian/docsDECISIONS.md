---
source_file: "docs/DECISIONS.md"
type: "document"
community: "Community 34"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_34
---

# docs/DECISIONS.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/DECISIONS.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md) · 196 lines

Recent commits:

- 2026-12-05 · `7a096ca0` · fg view: a slice shows a distance only where the engine certified one
- 2026-12-05 · `2a15449e` · tests: real files in two tiers, and one failure for each file where the signs disagree
- 2026-12-05 · `536867b9` · docs: step 2c as built, and its part of the report
- 2026-12-05 · `b718c762` · docs: step 2b as built, and its part of the report
- 2026-12-05 · `04ba23d0` · docs: step 2a as built, and its report
- 2026-12-05 · `3d4ec6f4` · docs: step 2 starts, with fields without STEP and the feature layer
- 2026-12-04 · `f0e0731b` · fg view: a file without a solid is called "no solid", not "failed"
- 2026-12-04 · `a3f26214` · docs: the user's first two STEP files read at GATE S1; they are private
- 2026-12-03 · `5cf86227` · docs: P1 report, step 1 done, stopped at GATE S1
- 2026-12-03 · `9f2e69ce` · P1.0: verify format sources, add checked entity table
- and 3 earlier

### Full text

#### Decisions

Engineering decisions and why they were made. Decisions fixed by the brief (section 2) are in
`CLAUDE.md` and are not repeated. Each entry says whether it is cheap or expensive to change later.

##### Decided by you

From brief version 2, section 10, unless another source is named.

| # | Decision |
|---|---|
| U1 | The CAD user model is both API-first and feature history. API-first comes first. Feature history is an ordered view over the same graph, added in M7 |
| U2 | The names `fieldgeom` and `fg` are kept |
| U3 | GoogleTest and nanobind are acceptable |
| U4 | "Identical" for culling means value, gradient, patch id and status, bit for bit. It applies at C2 |
| U5 | The 500,000-move workload is a raster finishing pattern of a ball-end tool over a smooth analytic surface on a 100 mm block. Design for 16 GB of RAM. It applies at C2 |
| U6 | Coincident and tangent surfaces: ties are broken by index and reported as bound-only. This stands through Phase 2. Touching faces between assembly instances are listed in the P6 report |
| U7 | A minimal command-line tool in P1 to inspect a STEP file. Python bindings from P2 |
| U8 | Named parameters only. Expressions in M7. Angles in radians |
| U9 | The platform is a web application |
| U10 | CUDA is not installed until you approve it when P3 is next. If approved it is a 12.x release on D: or E: |
| U11 | The three definitions for the thesis check (which CPU reference, which hardware, what "equal error" means) are settled with you before gate G1 |
| U12 | Naming of faces that an edit splits or merges is done in M7, only as far as feature history needs it |
| U13 | The project's own code has no licence yet |
| U14 | The C1 pass criteria are not decided. They are explained and confirmed before C1 starts |
| U15 | **GATE 0, 2026-12-03.** You wrote "approved" while the GATE 0 documents were being finished. I read it as approval of `ARCHITECTURE.md` and of the P1 and P2 pass criteria. It does not cover CUDA, Node.js or the Phase 4 roadmap. This reading is question A4 in `OPEN_QUESTIONS.md` |
| U16 | **Your own STEP files are private and secret, 2026-12-04.** They are kept on this computer only: never committed, never pushed, never sent to a service. The same holds for what is made from them (reports, view pages, pictures). Nothing about the parts is written into this repository: no file names, sizes, shapes, counts or writing system |
| U17 | **The index of the views calls a file without a solid "no solid", not "failed", 2026-12-04.** You asked whether the many "partly" rows and the one "failed" meant failed tests. They did not. Your decision: change only that word, keep its colour, keep "loaded" and "partly" and everything else. "failed" remains for a file that cannot be read or a page that cannot be written |
| U18 | **Step 2 started, 2026-12-05.** You said it is time to start step 2, which opens GATE S1 |
| U19 | **Step 2 also gets fields without STEP and a feature layer, 2026-12-05** (`specs/P2.md`, sections 9 and 10). This pulls part of M7 and Phase 4 forward: the records only, not design commands, recognition or new node kinds. With it: datums, face names by role, a status for every feature, features that overlap and never just touch, one saved format. Tolerances and material come later. About a dozen SolidCraft reference parts and their expected numbers may be used in tests, with their licence notice |
| U20 | **B-spline edge curves are their own step right after step 2, behind its own gate and before step 3, 2026-12-05** (was question A3) |
| U21 | **Pass criteria 23 to 29 confirmed, 2026-12-05.** You answered "yes" to the table of the seven criteria for the shape file and the feature layer (`specs/P2.md`, section 10) |

##### Tooling

| # | Decision | Why | Cost to change |
|---|---|---|---|
| T1 | **CMake 3.24 or later, Ninja, CMake presets** | Already installed with the compiler. Presets make the MSVC and clang-cl builds one command each. 3.24 is the first version that lets a dependency be taken from the system or downloaded with one declaration | Cheap |
| T2 | **MSVC is the primary compiler, clang-cl the second** | Both are installed. Two front ends catch non-portable code and differing warnings early. No GCC is installed (see `ENVIRONMENT.md`) | Cheap |
| T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives considered: Catch2 (slower to build), doctest (lightest, but weaker parameterized suites) | Cheap now, moderate once there are many tests |
| T4 | **Property tests: a small in-house seeded generator, no property-testing library** | The properties need domain-specific generators (random field graphs) and domain-specific failure output (the scene). A library would add a dependency for little | Cheap |
| T5 | **Benchmarks: in-house harness, JSON output** | The brief requires accuracy to be reported with speed and comparisons at equal accuracy. A result record therefore needs error and bound fields, and memory, which general harnesses do not carry | Cheap |
| T6 | **Python bindings: nanobind** | Smaller and faster-compiling than pybind11, with direct support for exchanging arrays without copies, including arrays on a GPU, which fits the batch API. BSD-3-Clause. Used from P2 | Moderate once bindings exist |
| T7 | **clang-format 16** with a committed `.clang-format` | Already installed. One style, no discussion | Cheap |
| T8 | **`tools/build.ps1` is the entry point on Windows** | The compiler, CMake and Ninja are installed but not on PATH. The script finds them and changes nothing on the machine | Cheap |
| T9 | **Dependencies are declared in CMake and pinned by content hash. Nothing third-party is copied into the repository** | Keeps licences and versions explicit and honours the brief's rule about third-party code | Cheap |
| T10 | **Test STEP files are generated by a Python script of ours and committed under `tests/data/step/`** | Unit variants and deliberately damaged copies are exact and repeatable. The script is a test fixture, not a product feature, and is written independently of the C++ reader | Cheap |
| T11 | **Web stack, adopted when P4 starts: a C++ service with cpp-httplib and nlohmann/json, server-sent events for progress, and a browser UI in TypeScript with React, three.js and Vite** | One executable that also serves the UI, no Python runtime at a customer, permissive licences throughout. Reasons and alternatives are in `ARCHITECTURE.md` section 13.1 | Moderate. The protocol is the contract, the libraries behind it can change |
| T12 | **Before any npm package is adopted, a licence report of its whole dependency tree is produced. A copyleft or unidentified licence stops the adoption until you decide** | The product ships, and npm packages bring dependencies of their own | Cheap |

Third-party components in use:

| Component | Version | Licence | Used by | Shipped with the library |
|---|---|---|---|---|
| GoogleTest | 1.18.0 (release archive, SHA-256 `6e3191c1...37d8b5`, full value in `tests/CMakeLists.txt`) | BSD-3-Clause | tests only | No |
| pypdf | 7.2.0, in the local `.venv` | BSD-3-Clause | reading the reference PDFs | No |

Planned, not in use yet. Licences were read from each project's repository through the GitHub API
on 2026-12-03. Versions are pinned when each is adopted.

| Component | Licence | Planned for | Reaches customers |
|---|---|---|---|
| nanobind | BSD-3-Clause | Python bindings, P2 | Yes, compiled into the Python module |
| NumPy | BSD-style licence text. GitHub does not classify the file because it also lists bundled components | arrays in the Python API, P2 | As a dependency of the Python module |
| pytest | MIT | Python tests, P2 | No |
| cpp-httplib | MIT | the service, P4 | Yes |
| nlohmann/json | MIT | the service and the project file, P4 or earlier | Yes |
| TypeScript | Apache-2.0 | the browser UI, P4 | No, build tool |
| Vite | MIT | building the UI, P4 | No, build tool |
| React | MIT | the browser UI, P4 | Yes |
| three.js | MIT | 3D rendering in the browser, P4 | Yes |
| Vitest | MIT | UI tests, P4 | No |
| Node.js with npm | not checked yet | running the UI build tools, P4. Needs your approval to install | No |
| OpenVDB with NanoVDB | Apache-2.0 | a candidate only. Compared with a hash grid at gate G1 | Only if chosen |

Checked and excluded: Mongoose (an embedded web server), licensed under GPL version 2 or a
commercial licence.

##### Structure

| # | Decision | Why | Cost to change |
|---|---|---|---|
| S1 | **The project lives in its own folder, `fieldgeom`, with namespace `fg`** | The session started in your home folder. A repository there would have captured unrelated files. You confirmed the names (U2) | Cheap now, grows with every file |
| S2 | **Modules and dependency order as in `ARCHITECTURE.md` section 2** | Keeps the model (graph) free of evaluation code and keeps the cache, sweep method and backend replaceable, as the brief requires | Expensive once M2 exists |
| S3 | **The graph is an immutable value. An edit returns a new version** | No hidden state, safe to share across threads, old versions stay valid for diff and undo | Moderate |
| S4 | **Line endings are LF in the repository, enforced by `.gitattributes`** | Byte-identical files across machines, which deterministic serialization will rely on | Cheap |
| S5 | **The engine and the applications are separate. One facade (`fg::api`) has three faces: C++, Python and an HTTP service. Clients contain no geometry code** | Required by the brief. It keeps the Phase 1 viewer and the Phase 4 applications replaceable front ends of one engine | Expensive once clients exist |
| S6 | **Every change to a project is a command that produces a new immutable revision. Undo and redo move between revisions** | No inverse operations to write and get wrong. The history is also a script and a recovery journal | Expensive once commands exist |
| S7 | **The STEP reader produces neutral B-rep data (`fg::brep`) and knows nothing about fields. The kernel knows nothing about STEP** | A second CAD format is a second importer. The reader can be tested without the kernel | Moderate |
| S8 | **An importer cannot skip an entity silently: every instance is used, ignored by a stated rule, or reported, and the three counts must add up** | The brief's "never fail silently", enforced by a test instead of by care | Cheap |
| S9 | **Imported data is stored beside the project by content hash, not inside the graph** | The model file stays small and comparable as text, and revisions share data | Moderate |

##### Numerics

| # | Decision | Why | Cost to change |
|---|---|---|---|
| N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |
| N2 | **Tape instructions are whole primitives, not arithmetic operations** | Identity, closest point, class and tight ranges are properties of primitives | Expensive after M1 |
| N3 | **Intervals round outward with `nextafter`. The rounding mode is never changed** | No hidden global state, safe with threads and optimizers. Costs at most one extra unit in the last place per operation | Cheap, it is inside one class |
| N4 | **The CPU reference evaluates points as degenerate intervals** | The reported error bound is then rigorous. A faster plain-float64 path can be added later and tested against it | Cheap |
| N5 | **Kernels use only correctly rounded operations (add, subtract, multiply, divide, square root)** | Makes results reproducible across compilers and makes interval enclosures simple to prove. Trigonometry is confined to building transforms | Moderate |
| N6 | **No fast-math, no fused multiply-add contraction, checked by a test** | Both silently break N3 to N5 | Cheap |
| N7 | **Culling is value-preserving: a primitive is dropped only when ranges prove it cannot win** | Makes "identical with and without culling" true by construction | Moderate |
| N8 | **GPU backend: CUDA 12.x, behind the backend interface** (needs your approval to install, asked when P3 is next) | The only GPU here is an NVIDIA GTX 1080. CUDA offers arithmetic with a chosen rounding direction, which interval bounds on the GPU need. CUDA 13 dropped this card, so 12.x is the ceiling | Moderate, the interface isolates it |
| N9 | **An imported solid is one leaf whose value is the exact distance to its trimmed faces. It is not tessellated and not converted to a Boolean expression** | It is EXACT on both sides, where a Boolean expression is only a bound away from the surface, and every value keeps its face | Expensive after P2 |
| N10 | **The sign of an imported solid comes from the nearest face, edge or vertex (Bærentzen and Aanæs 2005). Ray crossing parity is the fallback where that rule cannot decide, and the independent check in tests** | Local, exact for a valid shell, and uses the topology STEP states. Winding numbers are global, approximate and slow, and are kept as the replacement fallback if real files need them | Moderate |
| N11 | **The tolerance of a file is measured at import and `2 x tau` is part of every error bound** | A STEP file defines its solid only up to the exporter's tolerance. Reporting less would be a false claim | Cheap |
| N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |
| N13 | **The in-trim test is three-valued (inside, outside, undecided), computed on intervals** | No decision near a face boundary is ever forced, and the cost of an undecided one is a known, tiny addition to the error bound | Cheap |
| N14 | **On the GPU, ranges may be formed from the value at the cell centre and the rate bound alone (Barbier 2025). Replacing far parts of a tree by a constant may classify cells but never answers a certified query** | Cheaper than interval kernels on the GPU with about the same pruning. The second half keeps certified results exact | Cheap, decided again with measurements in P3 |

##### Process

| # | Decision | Why |
|---|---|---|
| P1 | **Reference papers were taken only from the brief's links and legitimate open copies.** A suggestion made during the work to use a shadow library was not followed, because the brief rules it out | Brief section 11 |
| P2 | **Git author identity is set for this repository only** | No global identity existed and commits need one. Nothing global was changed |
| P3 | **Legal and patent observations are reported in chat only** | Brief section 7 |
| P4 | **Sample CAD files from anywhere but our own generator stay in `samples/`, which git ignores, and their terms are checked before use** | Brief section 7. Customer files may be confidential |
| P5 | **Each plan item gets a spec with pass criteria in plain language before it starts, and a report with every measured number when it ends** | Brief sections 5 and 8 |
| P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 entities, no mismatch. The four schemas agree on every entity the reader uses, apart from which attributes are optional | The ISO text is paywalled and is not used. A table that a script can check against the schemas does not depend on memory |
| P7 | **The exchange-file syntax follows the grammar of the format's third edition as found in a publicly hosted committee draft (ISO TC 184/SC 4/WG 11 N304). Facts were taken, no text.** Two consequences that are easy to get wrong: line breaks are not significant anywhere, even inside a token, and print-control directives may sit inside strings | The draft is not the published standard. Differences, if any, would show on real files |
| P8 | **Assembly placement follows the PDM Schema Usage Guide, release 4.3 (public at the implementor forum's site): `rep_1` and `transform_item_1` belong to the component, `rep_2` and `transform_item_2` to the assembly, and the transform takes item 1 onto item 2.** The reader also checks which representation each placement is a member of, and reports files that have them the other way round | The one real assembly file with a known writer available here (OpenCascade) follows it. Membership checking guards against writers that do not |
| P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at least five CAD systems, before your own files arrive |

##### Reader, report and view, as built in P1

| # | Decision | Why | Cost to change |
|---|---|---|---|
| R1 | **Who reports a fault: the instance where it is found. What depends on it reports `step.unusable`.** Error: something in a returned solid is wrong or missing, or the file is damaged. Warning: shape-like content that is not converted, or something suspicious. Info: a skip that is by design | One fault gives one message at the place to look, and the severity says whether the solid can be trusted | Cheap |
| R2 | **A part is one group of representations that describe the same shape.** Placements come from the relationship between two representations or from a mapped item, whichever the file uses | Both assembly mechanisms give the same tree. Tested on generated files of both kinds | Moderate |
| R3 | **A saved view (draughting model) places nothing.** A mapped item in it shows a part and is not an assembly placement | Found on two public NIST files, which read with phantom components or false errors before | Cheap |
| R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |
| R5 | **Bounding boxes hold vertices and edges: exact along lines, circles and ellipses, within a stated chord tolerance along B-splines.** Faces that can bulge beyond their edges are counted, not guessed | An honest box today. The exact box of such faces comes with the field (P2, P5) | Cheap |
| R6 | **The JSON report has a fixed layout and is compared byte for byte with a stored copy per test file.** `FG_UPDATE_REPORTS=1` rewrites the copies after a deliberate change | Any change in what the reader makes of a file shows up as a diff to read | Cheap |
| R7 | **An import job runs on its own thread, polls for cancel, and publishes its result only if it succeeds** | `ARCHITECTURE.md` section 12. A thread pool can replace the threads behind the same interface | Cheap |
| R8 | **`fg view` writes one page that holds its data as JSON in inert script blocks, with every "<" escaped, and builds all text with `textContent`** | A name inside an uploaded file must not be able to run as script in the page. Tested with a hostile name | Cheap |
| R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

##### Imported solids, scene, queries and slices, as built in step 2a

| # | Decision | Why | Cost to change |
|---|---|---|---|
| F1 | **A bound-only face is kept as one box. For a B-spline surface it is the box of its control points, and the surface's numbers are not validated before P5** | A lower bound that holds today. P5 replaces the box by the evaluated face | Cheap |
| F2 | **A face on a surface of revolution or of extrusion gets no box. Its solid then has no answer anywhere, and `face_set.unbounded` says so** | A box that is too small would certify wrong answers. The profile code these surfaces need comes with P5 or C1 | Cheap |
| F3 | **A solid names itself by a content id: the SHA-256 of a canonical dump of everything its answers depend on, the measured tolerance included.** The `FaceSet` node refers to the solid by it | S9. The same solid is the same resource wherever it comes from, and a change of the geometry is a change of the id | Moderate: saved projects will hold these ids |
| F4 | **`PatchId.face` of an imported solid is the index of the face in the part's model** | One number for every solid and every use of the part, and it leads straight to the STEP entity | Moderate: selections will hold it |
| F5 | **A cone face that holds its apex with no vertex or edge there reaches the apex: its box takes the apex in, and so does the box `fg inspect` reports** | Found by the check against real files. Before, such a cone was answered wrongly and certified | Cheap |
| F6 | **Inside or outside by rays: six fixed directions, and a ray is given up when it crosses a face's surface within `4 x tau` of the face's edges, on the face or beside it** | In a file with gaps a ray that close to an edge may pass both faces or neither. Found by the check against real files. A known limit is in `OPEN_QUESTIONS.md`, A6 | Cheap |
| F7 | **An import becomes one field (`api::Scene`): one `FaceSet` node per solid, a part is the union of its solids, a component the union of its part and one `Transform` per child occurrence over the child's shared node, the root the union of the root components** | The graph is the model. A part used many times is stored once | Moderate |
| F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |
| F9 | **Jobs are typed: `ImportJob`, `LoadJob` and `EvalJob` each give their own result, and only after success. The facade is interface 0.2.0.** A batch is evaluated in pieces of 1,024 points per worker and cancelled between pieces | A caller cannot read a result of the wrong kind or of a job that did not succeed. The samples do not depend on the number of threads (tested) | Cheap |
| F10 | **Queries take the compiled program, not a scene object** | There is no spatial index before P3, so a scene would only wrap the program. `ARCHITECTURE.md`, section 10, says where it returns | Cheap |
| F11 | **`closest_point` gives a point only where the witness check certifies it** | The search that finds it elsewhere is not built. A point that is not certified would be a guess | Cheap |
| F12 | **`fg probe` prints the value with the fewest digits that give the same number back, the side, the error bound, the status, the gradient, the part, the face and the occurrence. The closest point is given for a single point only. Exit code 2 when the model has errors or no field** | The same numbers a test compares. A list of points stays one line each | Cheap |
| F13 | **Slices in `fg view`: 5 planes per axis by default (`--slices`, 0 to 25), 81 samples on the longer side, reaching 15% beyond the model. Values are stored exactly (float64), error bounds as float32 rounded up** | A sample on the page must be the probe at its point, bit for bit. A bound rounded up never claims more than the engine does. Pages are about 1.4 to 1.9 MB | Cheap |
| F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |
| F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |
| F16 | **The Python bindings (P2 criterion 19) are not built in step 2** | `COST_PLAN.md`, "Slimmed P2". They wait until you say go | Cheap |
| F17 | **The test on real files reads at most 100 files of each top folder in the quick run, evenly spaced through the sorted names, and all of them with `FG_TEST_TIER=full`. A file where the two signs disagree gives one failure with its count** | A large public set (the BenchCAD edit set, 1,496 files) took 38 s in every run, and its first bad file hid two others behind the limit of ten failures. `OPEN_QUESTIONS.md`, A7, says what those three files are | Cheap |
| F18 | **The view page draws a distance only between four certified samples. Elsewhere the slice is chequered, the legend counts those samples, and the read-out under the pointer calls the number a guess.** The colour scale is set by certified values alone | You saw it on your own parts on 2026-12-06: where the engine's status was "unknown", the page painted the engine's guess in the colours of an answer, so a hollow showed as surface. A public part with 2 B-spline edges of 24 had 3,176 of 4,779 samples of one slice like that. The cause itself is the unread B-spline edges (part 2d) | Cheap |

##### The shape file, as built in step 2b

| # | Decision | Why | Cost to change |
|---|---|---|---|
| H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. The version number is there for that |
| H2 | **A number is written in the shortest form that reads back to the same float64, and minus zero as `-0`** | Saving and loading must not move a single bit of a result (P2 criterion 23). A number that is not finite cannot be written or read | Cheap |
| H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as something slightly different | Cheap to relax, costly to tighten later |
| H4 | **The JSON reader is our own** (`core/json_value`), limited to 64 MiB and 64 levels of nesting | No dependency for a small, fixed job. The limits keep a hostile upload from exhausting memory or the stack | Cheap |
| H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |
| H6 | **Ids are never given out twice, across a save and a load.** The file holds `next_ids` when an id was used and its node or parameter is gone | Persistent identity: a feature or a pick that names node 7 must never find another node under that number | Medium |
| H7 | **An imported solid is named in a shape file by its content id, and its data is not stored yet.** Loading such a file gives no field and says which solid is missing | The architecture stores imported data beside the file. That store is not needed before parts are saved with their imports (P6) | Cheap |
| H8 | **There is no checksum.** A changed digit gives another valid shape | The file is meant to be read, edited and compared by people. Measured: of 20,000 copies with one random damage, 19,645 were refused, 355 read as a whole shape, 211 of them a different one | Cheap to add later as an optional member |
| H9 | **A shape file that cannot be read loads as a scene without a field**, as a damaged STEP file does. `fg probe` then ends with code 2, and `fg view` calls it failed and writes no page | One rule for every kind of file: the load succeeds and the diagnostics say what is wrong | Cheap |
| H10 | **`fg view` shows a shape file as slices only, and the page's model tables stay empty** | Agreed in `specs/P2.md` (2b): a shaded picture needs meshing (P4). The tree of the shape comes with the feature layer (2c) | Cheap |

##### The feature layer, as built in step 2c

| # | Decision | Why | Cost to change |
|---|---|---|---|
| L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |
| L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |
| L3 | **The state of a feature is never stored. It is worked out from the field after every edit**: ok, changed, broken, not checked, waiting or missing, with what failed, where, and what to do. The worst finding gives the state | A stored state can be stale. `RFC 0024` of SolidCraft was the model for "what, where, remedy" (idea only) | Cheap |
| L4 | **A face is looked at by sampling the field** (`feature/check.h`): 20,000 seeded points per primitive (4,000 per imported solid) are put on the surface of its leaf, and the whole shape is evaluated there. A point shows when the field is zero within 1e-9 mm and the answer names that face. A round face is cut into 72 sectors of 5 degrees | There is no B-rep to look a face up in, and this uses only what every client can ask the field. **The limit:** an opening is seen only when a whole sector shows nothing, so one narrower than 10 degrees can be missed (measured in `reports/P2.md`, part 2c) | Cheap: ranges of the field over each sector would give an answer that cannot miss |
| L5 | **"Not checked" is a state of its own and is never reported as ok**: a ring asked of an imported or a flat face, a face that lies exactly in another face, a required face that has no name, a pattern that does not say what it repeats | Never fail silently: what was not looked at is said | Cheap |
| L6 | **A reference is resolved by its name only**: found by name, waiting (its maker is suppressed), missing (its maker was deleted) or not found. There is no code that picks the nearest face | P2 criterion 27. A reference that moves to another face without a word is the worst failure of history-based CAD | Costly to weaken: models would start to depend on guesses |
| L7 | **A face name is (feature, role, number) and holds where the face comes from now (node, face).** Rebuilding a feature from other nodes keeps its names and moves their origins, in one command | Whatever refers to "the wall of H1" still finds it after the hole became a counterbored one | Medium |
| L8 | **Edits are eleven typed commands, applied all or none** (`graph/history.h`). The shape that results must pass the graph's own rules and the records' rules, or nothing is changed. Their JSON form comes with the service (P4), under the names already given | `ARCHITECTURE.md`, section 12.3. Nothing can leave a shape half edited | Cheap |
| L9 | **Undo and redo move along a list of whole shapes. An edit after an undo drops what was undone** | A shape is a value, so there is no inverse operation to get wrong. The architecture's branches are not needed before there is a UI that shows them | Cheap |
| L10 | **A node whose removal would leave a Boolean with too few inputs cannot be removed alone.** A feature whose maker or face node is gone is not an error in a file: it is the state "missing" | The graph's rules are not relaxed for the feature layer. A file must be able to hold a model that waits for a repair | Cheap |
| L11 | **Every face of the shape is either in a feature (named by it, or under one of its makers) or listed as unrecognised.** An import starts with every face unrecognised. Recognising features in an import is not built | P2 criterion 28: nothing is left unaccounted for, and nothing is claimed that was not declared | Cheap |
| L12 | **A datum holds fixed numbers or parameters**: point, axis, plane or frame, in world millimetres | Enough to carry reference geometry through a file. A datum taken from a face (the axis of a hole) needs derived geometry and comes with M7 | Cheap |
| L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |
| L14 | **The outside check uses thirteen reference parts of SolidCraft under the MIT licence**, with the notice in `tests/data/oracle/NOTICE.md`. Each is built here from our own primitives; where a tool cuts through, it reaches 1 mm beyond. 100,000 points in the quick run, 1,000,000 with `FG_TEST_TIER=full` | U21 (criterion 29), and your yes to reusing these cases with their notice. A volume that is not ours is the only check so far that does not compare the engine with itself | Cheap |
| L15 | **A new module, `feature`** (`fg::feature`), above `eval` and beside `query` in the layering | Working out a state needs the compiled field. The records themselves stay in `graph`, which knows nothing about evaluation | Cheap |
<!-- context:end -->

## Connections
- [[Decisions made by the user (U1 to U17)]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_34