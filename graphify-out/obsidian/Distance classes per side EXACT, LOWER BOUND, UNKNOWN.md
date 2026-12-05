---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L32"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# Distance classes per side: EXACT, LOWER BOUND, UNKNOWN

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Min/max composition gives an exact zero surface but only bounds elsewhere

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Every node declares its output as EXACT distance, LOWER BOUND, or UNKNOWN, per side, and composition tracks this. Min/max composition gives an exact zero surface but only bounds elsewhere. The inexact regions are at convex creases. Smooth blends and warps break the distance property and their nodes must say so.

Open in VS Code: [docs/PROJECT_BRIEF.md:32](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:32)
<!-- context:end -->

## Connections
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `references` [INFERRED]
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - `references` [INFERRED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `references` [INFERRED]
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - `references` [INFERRED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `conceptually_related_to` [EXTRACTED]
- [[Technical requirements (brief section 3)]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics