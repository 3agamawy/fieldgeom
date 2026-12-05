---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reading List Papers"
location: "L845"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 8. Sweeps (Phase 2)
> | Method | Plan item | How the minimum is found | Guarantee |
> |---|---|---|---|
> | `LinearMoveSweep` | C1 | A convex tool moved along a line gives a convex function of `t`. Bracketing shrinks an interval that must contain the minimum | The value error is at most the bracket width times the move length, reported in `error_bound` |
> | `InvertedTrajectorySweep` | C3 (3-axis and 3+2), M4 (continuous 5-axis) | Branch-and-bound over `t` using `pose_range` and the tool's range function. A bounding sphere prunes far intervals (idea from Wang 2024). `t_hint` reuses the neighbouring answer (Sellán 2021) | Certified enclosure of the minimum, or bound-only if the budget runs out |
> | `ImplicitSvsdf`, `SpacetimeContinuation`, `ConservativeDepthBuffer` | M4 | Alternatives behind the same interface | As each paper provides. None gives a certified bound |

Open in VS Code: [docs/ARCHITECTURE.md:845](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:845)
<!-- context:end -->

## Connections
- [[C1 cusp test and sweep tests]] - `references` [EXTRACTED]
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[M4 continuous 5-axis swept volumes]] - `references` [EXTRACTED]
- [[Sellán, Aigerman, Jacobson 2021 Swept Volumes via Spacetime Numerical Continuation]] - `cites` [EXTRACTED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `references` [EXTRACTED]
- [[Wang et al. 2024 Implicit Swept Volume SDF]] - `cites` [EXTRACTED]
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers