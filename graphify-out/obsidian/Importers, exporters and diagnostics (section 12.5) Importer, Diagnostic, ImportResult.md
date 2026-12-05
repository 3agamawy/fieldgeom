---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Importer Interface"
location: "L1099"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Importer_Interface
---

# Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> **12.5 Importers, exporters and diagnostics**
>
> ```cpp
> class Importer {
>  public:
>   virtual ImporterInfo info() const = 0;                       // name, file extensions, version
>   virtual Probe probe(ByteSource&) const = 0;                  // cheap: is it mine, which schema, how big
>   virtual ImportResult import(ByteSource&, const ImportOptions&, JobContext&) const = 0;
>   virtual ~Importer() = default;
> };
>
> struct Diagnostic {
>   Severity severity;                 // info, warning, error
>   std::string code;                  // stable, e.g. "step.unsupported_surface"
>   brep::SourceRef where;             // entity id and type in the file
>   std::string message;               // plain language
>   std::string effect;                // what it does to results, e.g. "face treated as bound-only"
> };
>
> struct ImportResult {
>   std::vector<brep::Model> parts;
>   AssemblyTree assembly;             // occurrences and transforms
>   Units units;                       // as found in the file, converted to mm
>   double stated_tolerance, measured_tolerance;
>   std::vector<Diagnostic> diagnostics;
>   EntityCensus census;               // how many of each entity type the file contains
> };
> ```
>
> - STEP is the first importer (P1). STL is the second (P4, for cross-checking): a triangle mesh is
>   a face set whose faces are all planar, so it uses the same leaf.
> - **Never fail silently** is enforced by construction. An importer has no way to skip an entity
>   without either producing data for it or adding a `Diagnostic`. The census counts every entity
>   type seen, so "what is in my files and what is unsupported" (P6) is a report, not an
>   investigation.
> - Exporters mirror this interface: meshes first (P4 uses one internally to send geometry to the
>   browser), drawings and others in Phase 4. A post-processor is not an exporter. It has its own
>   interface (section 14).
>

Open in VS Code: [docs/ARCHITECTURE.md:1099](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1099)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]]
<!-- context:end -->

## Connections
- [[Diagnostic]] - `implements` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[ImportResult]] - `implements` [EXTRACTED]
- [[Importer]] - `implements` [EXTRACTED]
- [[Importers and exporters are plugins behind interfaces]] - `references` [INFERRED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [INFERRED]
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - `references` [EXTRACTED]
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - `references` [EXTRACTED]
- [[StepImporter]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Importer_Interface