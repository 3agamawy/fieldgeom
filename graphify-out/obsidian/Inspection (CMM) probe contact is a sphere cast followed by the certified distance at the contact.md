---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1421"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_33
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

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

Open in VS Code: [docs/ARCHITECTURE.md:1421](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1421)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_33