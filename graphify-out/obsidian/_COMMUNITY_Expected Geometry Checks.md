---
type: community
members: 19
---

# Expected Geometry Checks

**Members:** 19 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 11
- names from outside the repository: 2
<!-- context:end -->

## Members
- [[A project-local .venv holding pypdf, ignored by git]] - concept - docs/ENVIRONMENT.md
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - concept - docs/specs/P2.md
- [[B3 Python packages for P2 go into the project's own .venv]] - concept - docs/OPEN_QUESTIONS.md
- [[F16 the Python bindings (P2 criterion 19) are not built in step 2]] - rationale - docs/DECISIONS.md
- [[P2 criteria 13 and 14 special positions, and the fallback]] - concept - docs/specs/P2.md
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - concept - docs/specs/P2.md
- [[P2 criteria 8 and 9 distance against closed forms and against brute force]] - concept - docs/specs/P2.md
- [[P2 criterion 10 the largest error bound on the test models is at most 1 nm (a target until measured)]] - concept - docs/specs/P2.md
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - concept - docs/specs/P2.md
- [[P2 criterion 19 Python equals C++ bit for bit]] - concept - docs/specs/P2.md
- [[P2 pass criteria (22 checks)]] - concept - docs/specs/P2.md
- [[Part 2a criteria 1 to 18 and 20 to 22 pass; 306 of 306 tests on each compiler at the full tier]] - concept - docs/reports/P2.md
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - concept - docs/COST_PLAN.md
- [[Step 2 P2 slimmed, with slices (fg probe)]] - concept - docs/COST_PLAN.md
- [[T6 Python bindings with nanobind]] - rationale - docs/DECISIONS.md
- [[U3 GoogleTest and nanobind are acceptable]] - rationale - docs/DECISIONS.md
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - concept - docs/COST_PLAN.md
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - concept - docs/DECISIONS.md
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - concept - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Geometry_Checks
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_JSON Writer]]
- 4 edges to [[_COMMUNITY_Community 13]]
- 2 edges to [[_COMMUNITY_Community 144]]
- 2 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Community 46]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Community 122]]
- 1 edge to [[_COMMUNITY_Community 123]]
- 1 edge to [[_COMMUNITY_Community 162]]
- 1 edge to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Reader Core]]

## Top bridge nodes
- [[P2 pass criteria (22 checks)]] - degree 19, connects to 6 communities
- [[Step 2 P2 slimmed, with slices (fg probe)]] - degree 6, connects to 4 communities
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - degree 7, connects to 2 communities
- [[A project-local .venv holding pypdf, ignored by git]] - degree 4, connects to 2 communities
- [[U3 GoogleTest and nanobind are acceptable]] - degree 3, connects to 2 communities