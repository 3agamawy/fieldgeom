---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 36"
location: "L1206"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_36
---

# Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft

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

Open in VS Code: [docs/ARCHITECTURE.md:1206](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1206)
<!-- context:end -->

## Connections
- [[A C++ service, not a Python one]] - `references` [EXTRACTED]
- [[B2 Node.js with npm install, before P4]] - `references` [INFERRED]
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - `conceptually_related_to` [INFERRED]
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - `references` [INFERRED]
- [[Server-sent events, not WebSockets]] - `references` [EXTRACTED]
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - `semantically_similar_to` [INFERRED]
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - `references` [INFERRED]
- [[cpp-httplib (MIT, planned for the service in P4)]] - `references` [INFERRED]
- [[nlohmannjson (MIT, planned for the service and the project file)]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_36