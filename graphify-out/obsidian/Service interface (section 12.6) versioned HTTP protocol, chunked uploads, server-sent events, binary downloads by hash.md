---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1186"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Service interface (section 12.6): versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **12. Engine API, jobs, commands and the project model**
>
> This section is what "product-ready from day one" means in code. It is introduced in P1 and P2 in
> its smallest useful form, so that the command-line tool and the tests are already clients of it,
> and grows as each phase needs.
>
> **12.1 The facade**
>
> ```cpp
> namespace fg::api {
>
> struct ApiVersion { std::uint16_t major, minor, patch; };   // a major change may break clients
>
> class Engine {                       // owns the backend, the job system and the plugin registry
>  public:
>   static std::unique_ptr<Engine> create(const EngineConfig&);   // threads, backend, memory limit, seed
>   ApiVersion version() const;
>   BackendInfo backend() const;
>   std::unique_ptr<Project> new_project();
>   std::unique_ptr<Project> open_project(ByteSource&);
>   ImporterRegistry& importers();
>   ExporterRegistry& exporters();
> };
>
> class Project {                      // one document: a history of immutable revisions
>  public:
>   RevisionId head() const;
>   const project::State& state(RevisionId) const;     // a snapshot that never changes
>   CommandResult apply(const Command&);                // the only way to change a project
>   bool undo();
>   bool redo();
>   std::span<const HistoryEntry> history() const;
>   std::unique_ptr<Job> start(const JobRequest&);      // import, build cache, slice, mesh, report ...
>   void save(ByteSink&, RevisionId) const;             // deterministic bytes
> };
>
> }  // namespace fg::api
> ```
>
> - **No global state.** Two `Engine` objects in one process do not know about each other. The seed
>   for anything random is in `EngineConfig`.
> - **One facade, three faces.** The C++ API is this facade. The Python module wraps it. The service
>   exposes it over HTTP. A feature that exists in one exists in all three, because there is one
>   implementation.
> - **Versioned.** The facade, the service protocol and the file format each carry a version number.
>   A client states the version it was built for and is refused clearly when it is too old or too
>   new.
>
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
> ```
>
> *… 169 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:1187](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1187)
<!-- context:end -->

## Connections
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3