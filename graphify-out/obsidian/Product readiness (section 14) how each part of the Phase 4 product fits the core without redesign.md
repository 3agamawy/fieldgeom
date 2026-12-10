---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1319"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.5 Importers, exporters and diagnostics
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

Open in VS Code: [docs/ARCHITECTURE.md:1319](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1319)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - `references` [EXTRACTED]
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - `references` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [EXTRACTED]
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - `references` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33