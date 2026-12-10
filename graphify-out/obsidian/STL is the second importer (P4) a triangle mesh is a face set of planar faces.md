---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1167"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# STL is the second importer (P4): a triangle mesh is a face set of planar faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.1 The facade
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

Open in VS Code: [docs/ARCHITECTURE.md:1167](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1167)
<!-- context:end -->

## Connections
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3