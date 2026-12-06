---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Exchange-File Records"
location: "L1057"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Commands, revisions, undo and redo: every change is a command that produces a new immutable revision

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Undo is moving the head back one revision, so there are no inverse operations to get wrong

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

Open in VS Code: [docs/ARCHITECTURE.md:1057](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1057)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[Commands as built in step 2c eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)]] - `references` [EXTRACTED]
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[S6 every change to a project is a command that produces a new immutable revision]] - `semantically_similar_to` [INFERRED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Exchange-File_Records