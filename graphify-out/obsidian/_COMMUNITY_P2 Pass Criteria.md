---
type: community
members: 13
---

# P2 Pass Criteria

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[specsP2|docs/specs/P2.md]]: 12
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 1
<!-- context:end -->

## Members
- [[P2 criteria 13 and 14 special positions, and the fallback]] - concept - docs/specs/P2.md
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - concept - docs/specs/P2.md
- [[P2 criteria 8 and 9 distance against closed forms and against brute force]] - concept - docs/specs/P2.md
- [[P2 criterion 10 the largest error bound on the test models is at most 1 nm (a target until measured)]] - concept - docs/specs/P2.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - concept - docs/specs/P2.md
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 18 assemblies, with contacts reported as bound-only]] - concept - docs/specs/P2.md
- [[P2 criterion 19 Python equals C++ bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - concept - docs/specs/P2.md
- [[P2 pass criteria (22 checks)]] - concept - docs/specs/P2.md
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - concept - docs/COST_PLAN.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/P2_Pass_Criteria
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 2 edges to [[_COMMUNITY_Test Plan Rules]]
- 2 edges to [[_COMMUNITY_Python Bindings Plan]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]

## Top bridge nodes
- [[P2 pass criteria (22 checks)]] - degree 17, connects to 2 communities
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - degree 4, connects to 1 community
- [[P2 criterion 19 Python equals C++ bit for bit]] - degree 3, connects to 1 community
- [[P2 criterion 11 the in-trim test against the slow method]] - degree 2, connects to 1 community
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - degree 2, connects to 1 community