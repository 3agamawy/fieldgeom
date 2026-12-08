---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 137"
location: "L968"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_137
---

# Features as built in step 2c: Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fg::graph, stored in the shape file; owner_of and resolve by name only; not built: recognition, datums from faces, names for split faces, the feature tree in the view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> **Features, from step 2** (`specs/P2.md`, section 9; `DECISIONS.md`, U19). The feature layer is the
> `Feature` record of `PRODUCT_ROADMAP.md`, section 4, built early, with datums beside it. A feature
> names its faces by role, and a reference is stored as data (feature, role, origin, number) that
> resolves to a `PatchId`, so it survives a feature being rebuilt from other nodes. A name that is
> lost is reported and never replaced by the nearest face. The layer is records over the graph: it
> adds no evaluation code. "Feature" means a design feature everywhere; the part of a patch that a
> point lies on (face interior, edge or vertex) is an `ElementRef`.

Open in VS Code: [docs/ARCHITECTURE.md:968](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:968)
<!-- context:end -->

## Connections
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_137