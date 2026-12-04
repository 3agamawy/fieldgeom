# fieldgeom

A GPU-native, field-based geometry engine, and in the long run a CAD/CAM product built on it.

Geometry is represented as analytic signed distance fields: for any point in space, the engine
gives the distance to the part's surface, whether the point is inside or outside, which face of
the original model is nearest, and a certified bound on the error of that answer. A sparse,
adaptive grid is kept only as a cache derived from the analytic fields.

The aim is one kernel for design, machining and inspection: the same field graph that defines a
part is what gets machined, simulated and measured.

**Status:** early development. The first step of Phase 1 is done: the STEP reader (P1) and a
command-line tool, `fg`, that inspects a STEP file and writes a 3D outline view of it. The
conversion to distance fields (P2) has not started, so the engine does not produce a field yet.

## What works today

- **`fg inspect model.stp`** reads a STEP file (AP203, AP214 or AP242) and reports its units, its
  parts and assembly tree, its faces and edges by kind, whether each solid is a closed shell,
  bounding boxes in millimetres, the tolerance the file states beside the gaps actually measured,
  and every entity that was not converted. `--json` gives the same report in a fixed layout.
- **`fg view model.stp`** writes a self-contained HTML page: a 3D outline of the model's edges
  beside that report, with picking and colouring by face, instance or curve kind. The page needs no
  server and loads nothing from the network.
- **The engine API** (`fg::api::Engine`) runs an import as a cancellable job with progress. `fg` is
  a client of it, as every later UI will be.

What it does not do yet: there is no distance field, faces on B-spline surfaces are counted and
reported but not converted, and no independent reader has cross-checked the results.

Measured in December 2026, with details in [`docs/reports/P1.md`](docs/reports/P1.md): 183 tests
pass with MSVC and with clang-cl. The reader loads 37 public sample files (NIST and STEPcode test
files, which are not part of this repository) with 0 errors and 2,606 warnings: 42 solids, all
closed, 7,987 faces and 19,265 edges, the slowest file in 0.12 s. One of the files holds only
tessellated geometry, which is reported and not converted. 18.5% of the faces are not exact yet,
because they lie on a B-spline surface or have a B-spline edge.

## Design principles

- **Analytic fields are the source of truth.** Grids and bricks are caches.
- **Every result carries an error bound.** Bounds and culling use interval arithmetic, not
  sampling.
- **CPU reference first.** A float64 CPU implementation comes first. The GPU must match it within
  the stated bound.
- **Our own STEP reader, read-only.** STEP files are parsed and converted to fields. There is no
  B-rep modelling kernel.
- **Persistent identity.** Every surface patch maps back to the face and assembly instance it came
  from, and that identity survives edits.
- **Engine and app are separate.** The engine exposes a versioned API (C++, Python and a service
  interface). Every UI, including the first viewer, is a client of it. Long work runs as
  cancellable jobs with progress.
- **Conventions:** distances are negative inside (union = min). Lengths are in millimetres
  internally. Results are deterministic.

## Phase 1 build plan (current order)

Phase 1 delivers this: load a STEP model, convert it to the engine's distance-field
representation, and see, probe and check the result. To show real results early and allow a stop
at each step, it is being built in this order (details in
[`docs/COST_PLAN.md`](docs/COST_PLAN.md)):

| Step | What it delivers | Status |
|---|---|---|
| **1. Finish P1, with a first view** | `fg inspect` reports a STEP file's units, parts and assembly tree, faces and edges by kind, whether each solid is a valid closed shell, its real tolerance, and everything unsupported. `fg view model.step` writes a self-contained HTML page with a 3D outline of the model's edges beside that report | done |
| **Gate S1** | Hard stop. The views and sample files are checked before step 2 starts | the project is here |
| **2. P2 (slimmed), with slices** | `fg probe` gives distance, inside/outside, face and instance id, and error bound at any point. The view gains slices coloured by distance and by face, then an error-bound heat map | not started |
| **3. Finish the view** | Legend, layout, and speed on the largest file | |
| **4. GPU speed check** | GPU against CPU at equal error bound on an imported part's field | |

Deferred until these steps have been reviewed: the full web viewer (P4), freeform faces (P5),
hardening on real files (P6), and the Python bindings.

## All phases

### Phase 1: STEP in, distance-field engine, see it

| Item | Content | Status |
|---|---|---|
| P0 | Repository, build, test runner, benchmark harness | done |
| P1 | STEP reader: ISO 10303-21 parsing; AP203, AP214 and AP242 geometry and topology; units; assemblies; topology validation and measured tolerance | done ([report](docs/reports/P1.md)) |
| P2 | B-rep to field: the CPU float64 reference with error bounds | |
| P3 | GPU evaluation: face hierarchy with lower-bound culling, brick cache, GPU matching the CPU within the bound | |
| P4 | Upload and viewer, the first client of the engine API: face and instance tree, 3D view, sections coloured by distance, click-to-probe, error-bound heat map | |
| P5 | Freeform faces: trimmed B-spline surfaces with certified bounds; surfaces of revolution and extrusion | |
| P6 | Hardening on real files and larger assemblies | |
| Gate 1 | Review of Phase 1 | |

### Phase 2: cuts (after Phase 1 is approved)

| Item | Content |
|---|---|
| C1 | Cusp test and the tool-sweep tests |
| C2 | Guaranteed interval culling for tool sweeps, with a workload of 500,000 cutter locations |
| C3 | Cut playback for 3-axis and 3+2: tools, stock, toolpaths, G-code reading, deviation and gouge display |
| C4 | Simple toolpath generators: raster finishing and Z-level roughing |
| Gate G1 | Thesis check: the GPU against an optimized CPU reference at equal error |

### Phase 3: deeper engine

| Item | Content |
|---|---|
| M4 | Continuous 5-axis swept volumes |
| M5 | Curve tracing as field intersection, and 3D constant engagement |
| M6 | Accessibility and sequencing |
| M7 | CAD modelling layer: parametric editing, sketches, blends, shells, patterns, mass properties, meshing |

### Phase 4: the CAD/CAM product (planned only, built last)

| Item | Content |
|---|---|
| Q1 | CAD application: sketcher, feature tree, parametric editing, assemblies |
| Q2 | CAM application: setups, stock, tool library, operations, simulation, machine models and collision |
| Q3 | Post-processors and G-code output, with simulation of the emitted program |
| Q4 | Drawings (views, sections, dimensions) and 2D import |
| Q5 | Inspection (CMM): planning, probe paths, deviation reports |

The breakdown is proposed in [`docs/PRODUCT_ROADMAP.md`](docs/PRODUCT_ROADMAP.md). Nothing built in
Phases 1 to 3 should need to be thrown away or redesigned for Phase 4.

## Building

Windows with Visual Studio Build Tools 2022 (MSVC, with CMake, Ninja and clang-cl). The script
loads the compiler environment itself:

```powershell
./tools/build.ps1                    # configure, build and run the tests
./tools/build.ps1 -Preset clang-cl   # the second compiler
./tools/build.ps1 -Bench -Format     # also the benchmark harness and the format check
```

The first configure downloads GoogleTest, so it needs network access. See
[`docs/ENVIRONMENT.md`](docs/ENVIRONMENT.md) for the toolchain.

## Trying it

After a build, on one of the generated test models:

```powershell
./build/default/apps/fg.exe inspect tests/data/step/bracket.stp   # the report, as text
./build/default/apps/fg.exe view tests/data/step/bracket.stp      # writes out/view/bracket.stp.html
```

Open the written page in a browser. `fg view` takes several files at once and then also writes an
index page. `fg inspect` ends with exit code 0 when the model was read, 2 when it was read and has
errors, and 1 when it could not be read at all.

## Repository layout

| Path | Contents |
|---|---|
| `include/fieldgeom/`, `src/` | the C++20 library: core types, B-rep data model and checks, importers, STEP reader, inspection report, engine API |
| `apps/fg/` | the `fg` command-line tool and the page that `fg view` writes |
| `tests/` | unit tests, and generated STEP test files in `tests/data/step/` |
| `bench/` | benchmark harness |
| `tools/` | build script and helper scripts, including the STEP test-file generator |
| `docs/` | architecture, specifications, reports, decisions, open questions, task list |

## Documents

- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md): how the engine is built
- [`docs/specs/`](docs/specs/): specifications and pass criteria per plan item
- [`docs/reports/`](docs/reports/): what each finished plan item measured, starting with P1
- [`docs/TASKS.md`](docs/TASKS.md): current status
- [`docs/COST_PLAN.md`](docs/COST_PLAN.md): the current order of Phase 1
- [`docs/DECISIONS.md`](docs/DECISIONS.md) and [`docs/OPEN_QUESTIONS.md`](docs/OPEN_QUESTIONS.md)
