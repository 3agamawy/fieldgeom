---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 36"
location: "L1240"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_36
---

# A C++ service, not a Python one

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One executable that also serves the UI, with no Python runtime to install at a customer

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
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

Open in VS Code: [docs/ARCHITECTURE.md:1241](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1241)
<!-- context:end -->

## Connections
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_36