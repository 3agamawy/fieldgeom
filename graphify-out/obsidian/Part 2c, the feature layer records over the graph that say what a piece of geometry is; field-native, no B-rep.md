---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 200"
location: "L188"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_200
---

# Part 2c, the feature layer: records over the graph that say what a piece of geometry is; field-native, no B-rep

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 9. Added to step 2 on 2026-12-05 (`docs/DECISIONS.md`, U19)
> - **2c. The feature layer.** Records over the graph that say what a piece of geometry is. It is
>   field-native: a feature points at nodes, or for an imported part at (node, face). No B-rep.

Open in VS Code: [docs/specs/P2.md:188](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:188)
<!-- context:end -->

## Connections
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - `references` [EXTRACTED]
- [[Declaring, not designing a feature is declared on nodes or faces that exist; building and recognising features are later steps]] - `references` [EXTRACTED]
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - `references` [EXTRACTED]
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - `references` [EXTRACTED]
- [[Part 2c is done a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass]] - `references` [EXTRACTED]
- [[Part 2c the feature layer; 335 of 335 tests pass on both compilers at the quick tier]] - `references` [EXTRACTED]
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_200