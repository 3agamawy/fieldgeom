---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 123"
location: "L220"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_123
---

# P2 criterion 25, the hole test: a 40 x 30 x 12 block minus a 10 mm through hole; the feature layer survives an edit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 10. Pass criteria for the additions
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 25 | The hole test | the feature layer survives an edit | a 40 x 30 x 12 block minus a 10 mm through hole declared as a hole feature: on the wall the distance is 0 within its bound and the id leads to the feature; on the axis it is 5. Change the diameter to 20: the wall is at radius 10, feature and face names are unchanged, results far from the hole are bit-identical. Undo gives the first versio …

Open in VS Code: [docs/specs/P2.md:220](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:220)
<!-- context:end -->

## Connections
- [[Criterion 25 passes on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte]] - `references` [EXTRACTED]
- [[Pass criteria 23 to 29 for the additions, confirmed on 2026-12-05]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_123