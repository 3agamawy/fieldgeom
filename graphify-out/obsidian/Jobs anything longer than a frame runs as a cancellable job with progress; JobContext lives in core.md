---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Job Progress"
location: "L1013"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Job_Progress
---

# Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The engine never blocks its caller, and a cancelled job publishes nothing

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

Open in VS Code: [docs/ARCHITECTURE.md:1013](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1013)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[ImportJob]] - `implements` [INFERRED]
- [[JobContext]] - `implements` [EXTRACTED]
- [[JobProgress]] - `implements` [EXTRACTED]
- [[Long-running work runs as cancellable jobs with progress]] - `references` [INFERRED]
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - `semantically_similar_to` [INFERRED]
- [[Results of a job do not depend on scheduling or on the number of threads]] - `references` [EXTRACTED]
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Job_Progress