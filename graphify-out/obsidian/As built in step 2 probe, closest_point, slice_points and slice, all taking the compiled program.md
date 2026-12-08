---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 119"
location: "L982"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_119
---

# As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program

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

Open in VS Code: [docs/ARCHITECTURE.md:982](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:982)
<!-- context:end -->

## Connections
- [[F10 queries take the compiled program, not a scene object]] - `references` [INFERRED]
- [[probe()]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_119