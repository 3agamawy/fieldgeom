---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1111"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Project model (section 12.4): Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> **12.2 Jobs**
>
> Anything that can take longer than a frame runs as a job: importing a file, building a cache,
> extracting a mesh, a large batch of probes.
>
> ```cpp
> enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
>
> struct JobProgress { JobState state; std::string stage; double fraction; };   // fraction < 0: unknown
>
> class Job {
>  public:
>   JobId id() const;
>   JobProgress progress() const;      // cheap, callable at any time from any thread
>   void cancel();                     // cooperative
>   JobResult wait();                  // output handles, diagnostics, or the failure
> };
>
> class JobContext {                   // what the running code sees. It lives in core, so kernels and
>  public:                             // importers report progress without depending on the facade
>   void report(std::string_view stage, double fraction);
>   bool cancelled() const;            // checked between chunks of work
> };
> ```
>
> - **The engine never blocks its caller.** `start` returns at once. Progress is polled or pushed.
> - **Cancellation is cooperative and clean.** Workers check between chunks. A cancelled job
>   publishes nothing: outputs appear only when a job succeeds, all at once.
> - **Results do not depend on scheduling.** The output of a job is a function of its inputs, its
>   parameters, the engine version and the backend's precision class. It does not depend on the
>   number of threads or on what else is running.
> - **Outputs are stored by content hash** (meshes, slices, reports). A repeated request is answered
>   from the store, and a large output can be fetched in pieces.
>
> As built in step 2 (interface 0.2.0, `include/fieldgeom/api/engine.h`; step 3 made it 0.3.0 with
> `Engine::surface` and its `SurfaceJob`, the drawn surface): there is no `Project` yet.
> `Engine::load` and `load_file` start a `LoadJob` (read the file, then build the scene),
> `Engine::evaluate` starts an `EvalJob` over a batch of points, and `ImportJob` reads without
> building a field. Each job class gives its own typed result (`result()`, `scene()`, `samples()`)
> only after it succeeded; `wait()` returns the final state and `failure()` the reason in words. A
> batch is evaluated in pieces by `EngineConfig::threads` workers, cancelled between pieces, and the
> samples are the same bits for any number of threads (tested with 1, 2, 4 and 5).
>
> Since step 5 (interface 0.4.0) an engine made with `EngineConfig::gpu` answers on the GPU where the
> caller allows an error (`EvalOptions::within_mm` above 0) and the field is solids in their places.
> Everything else, and every point the GPU leaves open, goes to the reference. `EvalJob::gpu()` and
> `SurfaceJob::gpu()` return a `GpuUse`: whether the GPU was used, why not, and how many points it
> left to the reference. Simulations of a tool (`brep::score`, `gpu::score`) are not behind this
> facade yet (`OPEN_QUESTIONS.md`, B15).
>

Open in VS Code: [docs/ARCHITECTURE.md:1111](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1111)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[A project is saved as canonical JSON plus resources named by content hash]] - `references` [EXTRACTED]
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3