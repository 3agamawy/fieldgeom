---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L1041"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Results of a job do not depend on scheduling or on the number of threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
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

Open in VS Code: [docs/ARCHITECTURE.md:1041](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1041)
<!-- context:end -->

## Connections
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity