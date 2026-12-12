---
type: community
members: 5
---

# Community 355

**Members:** 5 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - rationale - docs/specs/M0.md
- [[T5 benchmarks use an in-house harness with JSON output]] - rationale - docs/DECISIONS.md
- [[The benchmark harness is a library so that it can be unit tested]] - rationale - bench/CMakeLists.txt
- [[The harness records the compiler and the build type with every run]] - concept - bench/CMakeLists.txt
- [[benchCMakeLists.txt]] - document - bench/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_355
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Community 256]]
- 2 edges to [[_COMMUNITY_Community 344]]
- 2 edges to [[_COMMUNITY_Community 184]]
- 1 edge to [[_COMMUNITY_Community 310]]
- 1 edge to [[_COMMUNITY_Community 327]]
- 1 edge to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 73]]

## Top bridge nodes
- [[The benchmark harness is a library so that it can be unit tested]] - degree 6, connects to 3 communities
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - degree 6, connects to 3 communities
- [[benchCMakeLists.txt]] - degree 4, connects to 2 communities
- [[T5 benchmarks use an in-house harness with JSON output]] - degree 4, connects to 2 communities