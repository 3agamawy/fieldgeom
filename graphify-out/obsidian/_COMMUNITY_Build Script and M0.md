---
type: community
members: 11
---

# Build Script and M0

**Members:** 11 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[README|README.md]]: 5
- [[build.ps1|tools/build.ps1]]: 3
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
<!-- context:end -->

## Members
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[README]] - document - README.md
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - concept - README.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[build.ps1]] - code - tools/build.ps1
- [[fieldgeom a GPU-native, field-based geometry engine, and in the long run a CADCAM product]] - concept - README.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Build_Script_and_M0
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 2 edges to [[_COMMUNITY_Community 94]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 2 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Reference Rules and Papers]]

## Top bridge nodes
- [[README]] - degree 11, connects to 4 communities
- [[build.ps1]] - degree 8, connects to 2 communities
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - degree 3, connects to 2 communities
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - degree 3, connects to 1 community
- [[Building on Windows with toolsbuild.ps1]] - degree 3, connects to 1 community