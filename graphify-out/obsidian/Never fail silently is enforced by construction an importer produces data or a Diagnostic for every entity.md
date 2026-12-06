---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 127"
location: "L1130"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_127
---

# Never fail silently is enforced by construction: an importer produces data or a Diagnostic for every entity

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

Open in VS Code: [docs/ARCHITECTURE.md:1130](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1130)
<!-- context:end -->

## Connections
- [[CensusEntry]] - `implements` [INFERRED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [EXTRACTED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_127