---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1130"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# A project is saved as canonical JSON plus resources named by content hash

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

Open in VS Code: [docs/ARCHITECTURE.md:1130](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1130)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3