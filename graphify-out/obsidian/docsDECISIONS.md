---
source_file: "docs/DECISIONS.md"
type: "document"
community: "Community 173"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_173
---

# docs/DECISIONS.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/DECISIONS.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md) · 306 lines

Recent commits:

- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `38314dd79` · docs: P4 as built, decisions and environment
- 2026-12-08 · `be38a35c5` · Notes and report: 61 refused files are read, overlapping coils are one body
- 2026-12-08 · `4fe5492f3` · Report on freeform faces, and what is left without a side
- 2026-12-08 · `3c814be7e` · Report on the last 1% of the distances, and freeform design noted for M7
- 2026-12-08 · `0e5ceb98b` · Report: small changes with a fixture, and simulations an AI can call
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `6218de63c` · Docs: result of exact distances for designed parts
- 2026-12-07 · `6f97f7d34` · Docs: the table of a designed part is agreed (U33)
- and 28 earlier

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
| U22 | **Part 2d started and its pass criteria 30 to 35 confirmed, 2026-12-06** (`specs/P2.md`, sections 11 and 12). Hyperbola and parabola edges are read in it together with the B-spline edge curves. Meshes, sheets and wireframe wait until a part of yours needs one (`OPEN_QUESTIONS.md`, A8). You also allowed me to read, from the view pages of your two own files, the shares of slice samples by status, and nothing else, to report what 2d changes for them |
| U23 | **Step 3 started, with a shaded 3D view for shape files added to it, 2026-12-06** (`specs/P2.md`, section 13). Its pass criteria 36 to 39 were given to you that day, and you started the step without changing them. The targets of criterion 38 are set with you from the numbers measured in the step |
| U24 | **Step 4 started, 2026-12-06.** You approved the CUDA download and the pass marks 40 to 42 (`specs/STEP4.md`), and that I go straight through to the speed result. This answers B1 and ends U10 |
| U25 | **The heavy work moves to the GPU before the web viewer is built, 2026-12-07.** In three stages (`reports/STEP5.md`): preparing a part, keeping the data on the GPU and solving the leftover points there, then `fg view` and `fg probe`. The processor keeps reading the file, giving the GPU its work, single points, and the exact reference that judges the GPU. Not covered: shape files, the shaded surface of STEP parts, freeform faces |
| U26 | **What the GPU work is for: an AI that optimises toolpaths and designs by running thousands of simulations quickly, 2026-12-07.** So the measure is simulations a second, and the work must be able to spread over many GPUs. The time for one part is not the measure |
| U27 | **Designs are for milling unless you say a part is made additively, 2026-12-07.** They must respect milling DFM, design for cost, and proper GD&T. Both GD&T standards are kept, ASME Y14.5 and ISO, as a choice for the user |
| U28 | **A fixture is supplied by the user, or else the engine comes up with one together with the toolpath, 2026-12-07.** The user says what comes first, for example cost, speed or finish, and the search follows that |
| U29 | **Force, wear and other cutting physics stay out for now and can be added later, 2026-12-07.** The brief's line stands. To keep it possible, scores are exchangeable parts of the search, and the cutting simulation keeps how much material the tool is in (`ARCHITECTURE.md`, "Engagement") |
| U30 | **Every part gives its implicit field equation, and that is called the fingerprint of the part, 2026-12-07.** Asked for as work after what is running now. A part that is moved or turned keeps its fingerprint. Any change to the part itself changes it. |
| U31 | **The four marks for the fingerprint, agreed on 2026-12-07.** 1. The same part, moved or turned, gives the same one. 2. A change of 0.001 mm or more gives another one, and so does a mirrored part. 3. The equation gives the engine's distances within 0.001 mm. 4. A part with faces that are not evaluated is marked as incomplete. Report: `reports/FINGERPRINT.md` |
| U32 | **A part that is designed here gives its field as one formula, straight from the design and without a STEP file, 2026-12-07.** The viewer shows it. STEP files, where the formula has to be worked out from the faces, come after |
| U33 | **The engine may work out the faces, edges and corners of a part that is designed here, 2026-12-07.** Chosen over a second GPU engine that works on the formula alone. The formula stays the design. The table is made from it, made again after every change, only read, and never healed: where it cannot be made, the engine says so and gives the marked bounds it gives today. So it is no B-rep modeling tool, which the brief rules out |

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
| T11 | **Web stack, in use since P4 (2026-12-08): a C++ service with cpp-httplib, and a browser UI in TypeScript with React and three.js, bundled by esbuild** | One executable that also serves the UI, no Python runtime at a customer, permissive licences throughout (64 npm packages, all MIT or Apache-2.0). Changed from the plan: esbuild instead of Vite and Vitest, because Vite 8 brings lightningcss under MPL-2.0, which is copyleft. The engine's own JSON code instead of nlohmann/json. Progress is asked for a few times a second instead of an event stream: less to keep alive, for one user on one machine. Results come in one small container of our own (`apps/service/pack.h`) instead of glTF, because cuts and maps need the same thing. Uploads stay in memory and are never written to disk | Moderate. The protocol is the contract, the libraries behind it can change |
| T12 | **Before any npm package is adopted, a licence report of its whole dependency tree is produced. A copyleft or unidentified licence stops the adoption until you decide** | The product ships, and npm packages bring dependencies of their own | Cheap |

Third-party components in use:

| Component | Version | Licence | Used by | Shipped with the library |
|---|---|---|---|---|
| GoogleTest | 1.18.0 (release archive, SHA-256 `6e3191c1...37d8b5`, full value in `tests/CMakeLists.txt`) | BSD-3-Clause | tests only | No |
| pypdf | 7.2.0, in the local `.venv` | BSD-3-Clause | reading the reference PDFs | No |

Planned, or in use where the table says so. Licences were read from each project's repository through the GitHub API
on 2026-12-03. Versions are pinned when each is adopted.

| Component | Licence | Planned for | Reaches customers |
|---|---|---|---|
| nanobind | BSD-3-Clause | Python bindings, P2 | Yes, compiled into the Python module |
| NumPy | BSD-style licence text. GitHub does not classify the file because it also lists bundled components | arrays in the Python API, P2 | As a dependency of the Python module |
| pytest | MIT | Python tests, P2 | No |
| cpp-httplib 0.67.0 | MIT | in use since P4: the service | Yes |
| TypeScript 7.0.2 | Apache-2.0 | in use since P4: the browser UI | No, build tool |
| esbuild 0.28.2 | MIT | in use since P4: bundling the UI | No, build tool |
| React 19.3.1 (with react-dom and scheduler) | MIT | in use since P4: the browser UI | Yes |
| three.js 0.187.0 | MIT | in use since P4: 3D rendering in the browser | Yes |
| Node.js 26.14.0 with npm | MIT. Two setup scripts of its ICU part mention the GPL, with an exception for such use | in use since P4: running the UI build tools and tests | No |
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

##### Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d

| # | Decision | Why | Cost to change |
|---|---|---|---|
| E1 | **Such an edge is held as Bezier pieces whose control points are small boxes round the exact ones** (`brep/bezier.h`). Nothing is fitted and nothing is replaced by a polyline | The pieces say exactly what the file's numbers say, so the edge adds no error of its own. The nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed with certainty | Medium |
| E2 | **A hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2.** Only add, subtract, multiply, divide and square root are used | The kernel's rule (N5): the same bits on every platform (criterion 35). No hyperbolic function is ever called | Cheap |
| E3 | **A B-spline curve is evaluated up to degree 16** (`kMaxCurveDegree`). Above it, and when a weight is not positive, a knot decreases or the data is missing, the edge is refused with its own reason | The intervals widen with the degree, and the kernel is tested up to degree 11 (criterion 30). A curve that is refused is said, never guessed | Cheap: one constant, and the test's range with it |
| E4 | **A crossing of a path with such an edge counts only when it is certain**: one simple root, strictly inside a piece. Places that are not certain are settled by the ends of the stretch (the parity of all crossings is the parity the two ends give), or the path answers "cannot tell" and another path is tried | The in-trim test counts crossings. A crossing counted wrongly is a confident wrong answer, and criterion 31 allows none | Costly to weaken |
| E5 | **On a sphere or a torus, a face with such edges gets its known point from the boundary point nearest to a probe** (`side_by_nearest`): the probe is on the edge's left or right there. On a torus this is used only below 0.9 of the smaller of the tube's radius and the hole's | The older way needed a circle of the surface that the boundary certainly does not reach. The limit on a torus is the distance below which a ball touches it in one place only (my own argument, written at the function) | Cheap |
| E6 | **A torus face that is no rectangle in its two angles is tested with three rings** (circles round the axis at fixed tube angles). A point is carried along its tube circle to a ring, then along the ring to a known point, and the side changes with every crossing on the way. The rectangle reading is tried first | A cross hole or a cut gives torus faces whose boundary does not follow the torus's own circles. Three rings, so that a boundary that touches one still leaves another | Cheap |
| E7 | **A refused curve whose numbers are sound is boxed by its control points, whatever its degree, and its faces answer bound-only.** One whose numbers are not sound has no box: on a sphere or torus the surface itself bounds the face, on a plane, cylinder or cone nothing does, and the whole solid is left unanswered (`face_set.unbounded`) | A bound-only face is only true inside a box that certainly holds it. A curve with a negative weight can run anywhere, and an unbounded surface with such a boundary has no box (criterion 34) | Medium: a box from the face's other edges would keep the rest of the solid |
| E8 | **An edge keeps its own reason, and its face says "an edge of it ..." with it.** The test on real files adds up the faces not evaluated by reason | Never fail silently, and the next thing to build is read off the tally | Cheap |
| E9 | **The parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first one** (`parameter_of`) | Found by a public regression file: a vertex just before the seam was read as the start, both edges of a rim became the whole curve, and 31 points of one file had the wrong side. Our own fixture `sphere_bands_split_at_seam.stp` holds the case | Cheap |
| E10 | **`brep.gap` says between which two entities the widest gap is** | A solid's tolerance is its widest gap. In real files that is often one fitted curve that misses its surface, and the file's line numbers show which | Cheap |
| E11 | **The tolerance of a solid stays one number.** Every answer within about four times that of the surface is a band round zero, everywhere on the solid | Kept as built in 2a. Measured on public files: one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm. A tolerance for each edge would keep it local. Not built | Medium |
| E12 | **The test on real files reports two widest bounds: of all certified points, and of those whose side is known too** | A point can be certified with its side open: a surface point is certainly that near, so the value is zero give or take that distance. Those bounds are distances to the part, not errors, and hid the number that matters | Cheap |
| E13 | **On a torus the probes are twelve fixed places and, besides, a short step to either side of the middle of every edge of the face** | Found by four public NIST files: a small patch of a rounded edge lay where from every fixed place the nearest boundary point was a corner, which says nothing, and 10 such faces stayed unevaluated. Our own fixture `torus_piece.stp` holds the case | Cheap |
| E14 | **The table of what the test files must read as is one statement for each file** (`tests/data/step/expected_models.inc`, each entry the argument of a macro) | As one initializer it ran MSVC out of heap space (C1060) when the 51st file was added | Cheap |
| E15 | **The test on real files counts why every face is not evaluated, by preparing each solid once more with room for all the words.** A scene keeps the words of 50 faces a file | Criterion 33 asks that no face is left out only because of an edge of these kinds. With 6,372 reasons not kept that could not be said | Cheap |

##### Two fixes after the outside check, 2026-12-06

| # | Decision | Why | Cost to change |
|---|---|---|---|
| E16 | **The crossings of a path with an edge on such a curve are counted piece by piece.** A joint between two pieces is put on one side of the path's plane, the same for both pieces, as a vertex is for two edges (`cross_pieces` in `brep/trim.cpp`). Each piece then settles its own uncertain places | A9: a plane through the joints of a curve (the plane z = 0 of the cross hole, an axis plane of an arc written as a B-spline) meets it at a joint, and both pieces report it, one as certain and one not. Counted over the whole edge that could not be settled, and the answer was certain but up to 2.5 mm wide (5.3 mm on rewritten test models). Test: `CurveEdges.AJointOnAPathsPlaneIsCountedOnce` | Cheap |
| E17 | **The witness check completes a value only on the side the point is known to be on, or where the winning leaf finds the point on its own surface** (`src/eval/reference.cpp`). Otherwise the result keeps the status it had without the witness | ARCHITECTURE 6.2 says this. The code had also completed a known end that leaves both signs open, which beside a face that is not evaluated gave "0, give or take 39.5 mm, certified" (the BenchCAD propeller; E12's 89.8 and 113 mm). That was true, and said nothing. Test: `SolidLeaf.AWitnessDoesNotCertifyAPointWhoseSideIsNotKnown`. On the public files E12's first number went from 89.8 to 0.0312 mm (benchcad) and from 113 to 1.19 mm (solidcraft): what is left can only be points that their winning surface puts on itself (not traced) | Cheap |

##### The view, as finished in step 3

| # | Decision | Why | Cost to change |
|---|---|---|---|
| V1 | **The shaded surface is made by the engine (`fg::mesh`, job `Engine::surface`), not in the page** | The plan for P4 already puts meshes there. A test can then probe every triangle. Drawing the field directly in the browser would be a second evaluator, in float32, to keep right | Moderate |
| V2 | **Dual contouring on an octree that is refined by the smooth pieces a shape is cut from** (`src/mesh/elements.h`): a cell is fine enough when one piece reaches it, or two or three that meet at a clear angle | Sampling can miss a small hole in a big plate. The list of pieces cannot. Flat areas stay coarse | Cheap |
| V3 | **The drawing is checked while it is made, and cells around a point beyond the tolerance are split again.** What is still beyond it is drawn striped red and counted | The tolerance on the page is then a result and not a hope | Cheap |
| V4 | **Where no distance is certified, an upper bound comes from a point certainly inside and a point certainly outside, close together** | On edges and where faces coincide the engine certifies nothing. Without this rule the chassis was split into 500,852 triangles, with it 60,230 | Cheap |
| V5 | **One slice is picked, and two buttons act on it: "Field" shows the field on the whole slice, "Cross-section" cuts the shaded part open there.** Every page opens with the field on and nothing cut. The half that a cross-section takes away is fixed when it is switched on (the half facing the viewer) and changes only with "Flip side". Replaces the first rule of step 3 (2026-12-06), where a slice cut the shaded part open and was painted on the cut only | The user could not tell when the field would show: it showed around the part only with the shaded surface off, and shape pages opened without it. And the cut followed the camera, so the part changed sides when it was turned past the slice | Cheap |
| V7 | **Where a sample is not certified but its side is known, the slice shows the side: chequered blue inside, chequered brown outside.** The tone follows the value where it is a lower bound, and is one flat tone where no distance is promised. Grey chequer is left for samples whose side is not known. Narrows F18: a distance is still drawn plainly, with contour lines, only between four certified samples. You agreed on 2026-12-06 | The engine promises the side in every status (`eval/evaluator.h`), and the page hid it: the root of a boss on the test cube was grey though it is certainly material. The pattern keeps a lower bound from being read as a distance | Cheap |
| V6 | **The left column is one piece that scrolls: name, legend, report. The read-out has a place of its own, and the part is centred in what the panels leave free. In a window narrower than 900 px the column stands under the drawing.** The page reports its own overlapping panels, load time and frame time (`tools/check_view.sh`) | At 1280 x 720 the legend covered the part and hid the read-out. Pinned under the report it then cut the report off at a different line in each state, which read as a page that was not complete | Cheap |

##### The bricks and the graphics card, as built in step 4

| # | Decision | Why | Cost to change |
|---|---|---|---|
| G1 | **One kernel for both, `brep/brick_kernel.h`, in float32.** The card and the processor run the same lines and give the same bits: no fused multiply-add, no flushing of tiny numbers, exact division and square root | The comparison is then at equal error by construction, and a bug can be looked for on the processor | Medium: a faster kernel of its own for the card would lose this |
| G2 | **A leaf cell lists the faces, edges and corners that can be nearest to a point of it, relative to its own centre.** Each answers only where its own nearest point lies on it, and the smallest answer is the distance | The bricks hold the geometry and not sampled distances, so there is no interpolation error | Costly |
| G3 | **Every cell carries its own error bound, worked out in float64 when it is built.** A cell above 6.5e-4 mm is not written, and its points go to the reference | Keeps every stated error below 0.001 mm (mark 41) | Cheap |
| G4 | **A point that float32 cannot decide is handed back, never guessed.** The answer says why | Never fail silently | Costly to weaken |
| G5 | **What is left out of a cell's list is proven to be farther, by a bound over the whole cell** and not by sampling | The brief asks for bounds in culling | Medium |
| G6 | **An edge stays on the list even where its face covers it** | A file's edges lie off its faces by the file's gaps, and the reference answers with whichever is nearer. Leaving such edges out gave 3 wrong points in 100,000 on a NIST part. Keeping them costs 2% more cells | Cheap |
| G7 | **A cell is split while its work is above 8 entries and its share of the cube makes that worth it** (`BrickOptions::worth`) | Splitting everywhere fills the memory with cells that few points visit | Cheap |
| G8 | **Edges on ellipses, B-splines, hyperbolas and parabolas are chains of short segments and arcs in the bricks, each with a proven distance from the true curve** (2e-5 mm at most, `short_arc` in `brep/bezier.h`). They give a distance but do not tell the side. Only the cache does this: E1 still holds for the truth | A root search in float32 could not state a bound this small. The price is that points beside such edges can go back to the reference | Medium |
| G9 | **`nvcc` is called by a custom command and not as a CMake language** (`cmake/FgCuda.cmake`). Without a toolkit the build goes on and `fg::gpu` says that it is not there | The host part is then compiled by `cl` in the clang-cl build too, which `nvcc` does not support as a host compiler | Cheap |
| G10 | **The bricks are built level by level, in steps that each do one small thing many times over, independently** (`brep/brick_tree.h`). Long lists are cut into chunks. The processor and the GPU run the same steps and build the same bits. Replaces the builder of step 4, which went down the tree one cell at a time | One algorithm to keep right, and it can be looked into on the processor. The first levels have few cells and long lists, and would otherwise keep few cores busy | Costly |
| G11 | **What a cell keeps is decided in float32, with a margin for the arithmetic on every comparison. What is written into it is worked out in float64** (`brep/brick_parts.h`) | A wrong number in the first can only keep something that was not needed. Gaming GPUs are slow at float64, and the writing needs little of it | Medium |
| G12 | **Whether a foot point is inside a face is told by the nearest piece of the boundary, also while building.** Each cell hands its boundary pieces down to its children | The exact test of the reference walks the whole boundary. This is the rule the kernel already uses | Medium |
| G13 | **A cell the surface does not enter is asked for its side at up to 27 points, and else takes the side of a neighbour it touches** | No surface lies between two such cells. The builder of step 4 asked the reference on the processor | Cheap |
| G14 | **A corner where both edges run off the same way (a rounding that runs out) gets its side from the exact test, once, when the tables are filled** (`cusp_side`) | The sum of the two ways into the face is zero there. Without it 0.15% of the points of a NIST part went back, with it 0.007% | Cheap |
| G15 | **A point that knows its distance and not its side walks away from the surface until it comes to a place that knows** (`side_of`) | No surface is nearer than the distance, so every step inside that ball stays on the same side. It keeps clear of the surface by more than the gaps of the file | Cheap |
| G16 | **Where the box of a face that is not evaluated is just as near as the nearest face, the distance is given all the same**, with the difference in its bound | Such a box often touches the faces beside it. The reference says nothing there. The test checks the claim against the boxes themselves (`FaceSet::unevaluated`) | Cheap |
| G17 | **A point without an answer still says how far the surface is at least** | A simulation asks for the nearest place only. So the reference is asked just where a point could be that place | Cheap |
| G18 | **A simulation is scored on the GPU, and only the score comes back**: least clearance with its bound, where it is, the way out, and how many poses cut in (`brick_score.h`) | U26: thousands of simulations. The body is a set of balls, so a ball-nosed tip is exact and a cylinder is as good as its cover. Exact tool shapes belong to Phase 2 | Medium: the score is what a caller sees |
| G19 | **Several GPUs take shares of the poses from one list, and the scores are merged by the least clearance, then the first pose** | The order does not matter, so one GPU, several unequal ones and the processor give the same bits. Every GPU holds the whole part | Cheap |
| G20 | **For motions the cube is larger and the error may grow with the distance**, to 0.001 mm at 100 mm (`motion_options`) | The tool and its holder have to fit in. Float32 cannot keep 0.001 mm far from a large part: without this half of that cube had no list on `nist_ctc_04_asme1_rd`. The bound stays stated with every answer | Cheap |
| G21 | **The equation is the faces, edges and corners with their formulas, in a frame that the part gives**: origin at the mean of its points, axes from its own directions (`fingerprint.h`) | One formula of min and max would be another field wherever faces meet at an inner edge. This text gives the engine's field back, and a person can read it | Cheap: the format has a version |
| G22 | **The code is a hash of all numbers on a grid of 0.00020123 mm** | Two features that move 0.001 mm against each other move one of them by 0.00028 mm along an axis, so the grid sees it. No round number, so that usual sizes do not lie between two steps | A new step means new codes: the 1 in `FG1` |
| G23 | **A symmetric part has several frames that fit: all are tried, and what most of them see counts** | Which one comes first would depend on the order in the file | Cheap |
| G24 | **Seams of closed faces, the order in the file and its unit do not count. How a shape is cut into faces does** | The first three are ways of writing. The last would need faces to be merged, which is work on the B-rep | Cheap |
| G25 | **The formula uses min and max of simple distances, and the engine keeps its own distances** (`graph/fingerprint.h`) | The surface and the side are the same. Away from the surface the formula can give too little. The engine can too for a design, but less often, and it says where | Cheap |
| G26 | **The code of a design is made from its pieces, not from the faces they give, and starts with `FG1-FIELD`** | Faces would need B-rep Booleans. So the same shape made another way, or saved as STEP, has another code | Another kind of code can be added beside it |
| G27 | **Answers come from the GPU only where the caller allows an error (`EvalOptions::within_mm`). 0, the default, means the reference with every bit** | A caller that needs exact numbers cannot get others by accident. The surface allows a quarter of its tolerance, `fg probe --gpu` 0.001 mm | Cheap |
| G28 | **Several solids are answered together only where the nearest face is certainly on the outside of them all. Near a contact and inside two solids the reference is asked** (`brep/brick_scene.h`) | Where solids touch, a point between them is nearly 0 from both and deep inside the two together | Cheap |
| G29 | **What float32 cannot tell is asked again in float64, in a second run over those points** (`brep/brick_fine.h`) | In the same run it made every simulation a fifth slower (measured) | Cheap |
| G30 | **The viewer's bricks stop at 500,000 cells, and a part that does not fit on the GPU goes to the processor, which is said** | The development computer has little memory to spare, and 2,000,000 cells were no faster (measured) | Cheap |
| G31 | **An answer from the GPU states the allowance for a file's gaps that the bricks were proven with, and what the caller allows (`within_mm`) counts on top of it** (`api/gpu_evaluator.cpp`, review of step 5) | The allowance is the reference's: about two gaps. The engine added one, so its stated error was too small by a gap, and it counted that gap against the caller's allowance. Mark 41 puts the allowed error on top of the gaps, and the reference states those gaps too, so sending such a point to it gains nothing | Cheap |
| G32 | **A design's table is checked against its formula and refused when anything is in doubt. On the processor the formula answers where it is certain, and the table answers the rest** (`src/boundary`, `api/engine.cpp`, U33) | Surfaces that touch are where such tables go wrong, and a marked bound is better than a wrong distance. The formula has no rounding to speak of and is quick, and the table is slow near fitted edges | Cheap |
| G33 | **The GPU runs a design's formula in float32 with two certain ends for every distance, and shapes drawn in pieces are made one first** (`prim/formula.h`, `compile/formula.cpp`) | A design is ready in under 1 ms and thousands of versions fit on the GPU. Faces that are only seams of the drawing made 8 to 11% of the tool places unsure on parts with pockets. As one shape their distance is exact, and there is less to work out | Cheap |
| G34 | **Python talks to the engine through a small C interface with ctypes and NumPy, not nanobind** (`python/`) | Nothing has to be installed or fetched, and one file works with every Python version. Arrays go across without a copy into text | Cheap: the Python classes stay the same if nanobind comes later |
| G35 | **The engine keeps what a simulation prepared: the solids, joined on every GPU, and the motions. What is asked again is recognised and not made again** (`src/api/simulator.cpp`) | U26: an AI asks thousands of times with the same fixture. A GPU that fails drops everything, and the next call starts over | Cheap |
| G36 | **The balls of a tool's shank lie inside it, and what they miss is taken off the clearance. The balls of the holder cover it and are up to 1.5 mm too large** (`api/simulate.h`) | With one allowance for both, the 1 mm of the holder was taken off where the exact nose was nearest. A holder that is taken a little too large is the safe side | Cheap: exact tool shapes belong to Phase 2 |
| G37 | **A design's formula carries a list of the edges where its shapes meet. The exact distance is the smallest over the faces and those edges** (`compile/formula_edges.cpp`, `prim/formula_edges.h`) | Where the nearest place is such an edge, the formula alone gives only a lower bound. Each answer has a certain lower end and a place checked on the surface as its upper end, so a missing edge can only leave it open | Cheap |
| G38 | **A map of 16 x 16 x 16 cells per design says which shapes matter in each cell** (`active_in` in `prim/formula.h`) | 18 shapes at every point were 2.7 times slower than the bricks. A shape is left out only where its distance loses by more than the cell's size, so no bit of the answer changes and the processor needs no map | Cheap |
| G39 | **Every freeform surface becomes a grid of Bezier patches, and one search answers for all of them** (`brep/patch.h`) | B-spline surfaces and surfaces of revolution and extrusion are the same thing then, up to rounding, so there is one piece of code to prove right | Expensive: the whole search rests on it |
| G40 | **The search ends when a piece provably has one low point, and otherwise when both bounds are within 5e-5 mm** (`src/brep/patch.cpp`) | The control values of the squared distance give the proof without an interval Newton step. It also covers a ball's centre, where the nearest place is not a single point | Cheap |
| G41 | **Where rays cannot count a freeform face, the side is found by walking clear of the surface to a place whose side is known** (`FaceSetQuery::walk`) | A ray test for patches would be a second search to prove right. A step is 0.9 times what is certainly clear, so the side cannot change on the way | Cheap |
| G42 | **On the GPU a freeform face is a set of boxes that says "ask the processor"** (`bricks_build.cpp`) | Right answers now, at the processor's speed near such faces. The search on the GPU is a step of its own | Cheap: the boxes stay as the fallback |
| G43 | **A solid with freeform faces is searched for a surface that passes through itself. When it does, no side is given** (`CrossingSearch` in `face_set_build.cpp`) | Coil springs whose turns overlap got wrong sides that were called certain. Only for freeform solids so far: A7 is your choice. Since G46 such a solid is read as one body | Cheap |
| G44 | **An edge used four times or more, half of them each way, is sound: the solid touches itself there** (`check_shell` in `check.cpp`, warning `brep.shared_edge`) | Inside and outside are as clear as elsewhere. The sign at such an edge and its two ends comes from rays, because the rule for two faces does not hold there. Your word of 2026-12-08 | Cheap |
| G45 | **Two corrections to a file, each with a warning. Two vertices at one place that a loop steps between become one. A loop on a sphere or a torus that runs against all its neighbours is turned round** (`join_vertices` and `turn_loops` in `check.cpp`) | The distance between the vertices measures 0 in the files. On a sphere or a torus only the direction of a loop says which of two pieces is the face, so the file contradicts itself and the neighbours settle it. Loops on other surfaces are never turned. Our own tables of designs may use neither. Your word of 2026-12-08 | Cheap |
| G46 | **A solid whose surface passes through itself is one body: inside is where the surface goes around a point at least once** (`follow_ray` in `face_set.cpp`) | That is what overlapping turns of a spring mean. The outside distance stays exact. Inside an overlap the nearest piece of surface is not the boundary, so the depth is a lower bound and says so. Your word of 2026-12-08 | Cheap |
| G47 | **A ray counts a crossing of a freeform face only where one is proven, and is given up otherwise** (`src/brep/patch_ray.cpp`) | A missed or doubled crossing turns inside into outside. Cutting until the map is a contraction proves one crossing or none, with the rounding counted in | Cheap: the rest of the engine only asks for crossings |
| G48 | **The normal of a freeform face counts only where it is clearly larger than rounding** (`src/brep/patch.cpp`) | On the axis of a dome the surface shrinks to a point and its normal is noise. Points under such a place got a side from that noise, some of them the wrong one | Cheap |

##### The fixes after the viewer test, night of 2026-12-08 (`docs/plans/VIEWER_FIXES.md`)

| # | Decision | Why | Cost to undo |
|---|---|---|---|
| G49 | **A solid whose bricks do not fit on the card goes there in parts of space, one after the other, the part already there first. The bricks are built once on the processor; each part is a copy of the whole tree below its own grid cells** (`split_bricks`, `GpuEvaluator::by_parts`, item 4) | The part gives every point the same brick and list as the whole, so the bits are the same, and only the few points that walk into another part go back to the whole. A card with a quarter of the memory answered all 20,000 points of the bracket. Building each part on the card would need the tree cut by the builder | Cheap: the whole goes to the card when it fits |
| G50 | **A stated bound adds twice the largest gap of the faces that could be the nearest there, not of the whole solid. Every decision keeps the gaps of the whole solid, except whether a band holds the surface** (`FaceSet::gaps_near`, docs/specs/P2.md section 14, item 5) | One loose seam made every answer of a part look too coarse to mill by. Keeping the decisions leaves the bricks and every side as they were, so nothing on the card changes. A face whose edges the reader could not measure keeps the part-wide gap | Cheap: `FaceSetQuery::gaps_here` gives the old bound |
| G51 | **`--listen ADDRESS` lets the others on the local network in: the service binds that one address, accepts it as Host and Origin besides 127.0.0.1 and localhost, and still demands the key. Without the option it binds 127.0.0.1 as before. It never binds every address at once: 0.0.0.0, :: and IPv6 addresses are refused** (`Config::listen`, `listen_problem`, item 11) | Sharing needed a separate bridge program. Every address at once would also answer on networks nobody meant to share with, and the Host check (the guard against a web page that renames itself to this computer) needs the one name the others type. Plain http: the key and the parts can be read off the network, so the runbook says to share only on a trusted network | Cheap: leave the option out |
<!-- context:end -->

## Connections
- [[Decisions made by the user (U1 to U17)]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_173