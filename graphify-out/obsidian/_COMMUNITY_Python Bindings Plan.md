---
type: community
members: 9
---

# Python Bindings Plan

**Members:** 9 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 4
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 2
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
<!-- context:end -->

## Members
- [[A project-local .venv holding pypdf, ignored by git]] - concept - docs/ENVIRONMENT.md
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - concept - docs/specs/P2.md
- [[B3 Python packages for P2 go into the project's own .venv]] - concept - docs/OPEN_QUESTIONS.md
- [[Step 2 P2 slimmed, with slices (fg probe)]] - concept - docs/COST_PLAN.md
- [[T6 Python bindings with nanobind]] - rationale - docs/DECISIONS.md
- [[U3 GoogleTest and nanobind are acceptable]] - rationale - docs/DECISIONS.md
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - concept - docs/COST_PLAN.md
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - concept - docs/DECISIONS.md
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - concept - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Python_Bindings_Plan
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 2 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 2 edges to [[_COMMUNITY_P2 Pass Criteria]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Python Tools and Fixtures]]
- 1 edge to [[_COMMUNITY_Tooling Decisions]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]
- 1 edge to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 1 edge to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Cost Plan and README]]
- 1 edge to [[_COMMUNITY_GoogleTest and Dependencies]]

## Top bridge nodes
- [[Step 2 P2 slimmed, with slices (fg probe)]] - degree 5, connects to 4 communities
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - degree 7, connects to 3 communities
- [[A project-local .venv holding pypdf, ignored by git]] - degree 4, connects to 2 communities
- [[U3 GoogleTest and nanobind are acceptable]] - degree 3, connects to 2 communities
- [[B3 Python packages for P2 go into the project's own .venv]] - degree 4, connects to 1 community