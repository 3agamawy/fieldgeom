---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L971"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# The facade: Engine and Project; one facade with three faces, no global state, versioned

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A feature that exists in one face exists in all three, because there is one implementation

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

Open in VS Code: [docs/ARCHITECTURE.md:971](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:971)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[ApiVersion]] - `implements` [EXTRACTED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Engine]] - `implements` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `semantically_similar_to` [INFERRED]
- [[Stable, versioned engine API (C++, Python, service interface)]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity