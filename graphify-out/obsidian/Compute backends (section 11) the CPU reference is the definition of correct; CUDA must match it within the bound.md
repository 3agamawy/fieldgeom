---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 242"
location: "L980"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_242
---

# Compute backends (section 11): the CPU reference is the definition of correct; CUDA must match it within the bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> *As built in step 2c* (`DECISIONS.md`, L1 to L15). The records are in `fg::graph`
> (`graph/feature.h`): `Feature`, `FaceName` (role, number, and the node and face it comes from now),
> `FaceRef`, `Datum`, and a catalogue of 27 kinds with a rule per role. They are stored in the shape
> file. `owner_of` turns a `PatchId` into the feature and face name, and `resolve` turns a reference
> into faces, by name only. What state a feature is in is worked out in a module of its own,
> `fg::feature` (`feature/check.h`), which needs the compiled field: it samples the field on each
> named face. Not built: recognising features in an import, datums taken from faces, names for the
> pieces of a face that is cut in two, and the tree of features in the view page.

Open in VS Code: [docs/ARCHITECTURE.md:980](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:980)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `semantically_similar_to` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_242