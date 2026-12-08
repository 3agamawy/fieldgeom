---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L872"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Inverted trajectory: the swept field is the smallest tool distance over the motion

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.2 Pruning rule
> For a min node over a region, child `j` is dropped when its lower bound over the region is strictly
> greater than the smallest upper bound among the children. For a max node, the mirror rule. A
> dropped child can never win anywhere in the region, not even on a tie, so evaluating the pruned
> program gives the same value, the same winner and the same patch id as evaluating the full one.
> This is the rule in Keeter 2020 applied to leaves. Barbier 2025 arrives at the same rule from
> values at the cell centre and confirms that the pruned tree is value-preserving.

Open in VS Code: [docs/ARCHITECTURE.md:872](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:872)
<!-- context:end -->

## Connections
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `references` [EXTRACTED]
- [[Wang et al. 2025 Swept Volume Computation with Enhanced Geometric Detail Preservation]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_2