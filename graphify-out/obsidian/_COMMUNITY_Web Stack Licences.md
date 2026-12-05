---
type: community
members: 17
---

# Web Stack Licences

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 11
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 3
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
<!-- context:end -->

## Members
- [[A C++ service, not a Python one]] - rationale - docs/ARCHITECTURE.md
- [[A project-local .venv holding pypdf, ignored by git]] - concept - docs/ENVIRONMENT.md
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - concept - docs/specs/P2.md
- [[B3 Python packages for P2 go into the project's own .venv]] - concept - docs/OPEN_QUESTIONS.md
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - concept - docs/DECISIONS.md
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - concept - docs/ARCHITECTURE.md
- [[Server-sent events, not WebSockets]] - rationale - docs/ARCHITECTURE.md
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - rationale - docs/DECISIONS.md
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - rationale - docs/DECISIONS.md
- [[T6 Python bindings with nanobind]] - rationale - docs/DECISIONS.md
- [[Third-party components in use and planned, with their licences]] - concept - docs/DECISIONS.md
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - concept - docs/DECISIONS.md
- [[U3 GoogleTest and nanobind are acceptable]] - rationale - docs/DECISIONS.md
- [[cpp-httplib (MIT, planned for the service in P4)]] - concept - docs/DECISIONS.md
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - concept - docs/DECISIONS.md
- [[nlohmannjson (MIT, planned for the service and the project file)]] - concept - docs/DECISIONS.md
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - concept - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Web_Stack_Licences
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Community 94]]
- 3 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 3 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 2 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_Community 124]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 91]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]

## Top bridge nodes
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - degree 12, connects to 3 communities
- [[Third-party components in use and planned, with their licences]] - degree 9, connects to 3 communities
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - degree 7, connects to 2 communities
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - degree 7, connects to 2 communities
- [[A project-local .venv holding pypdf, ignored by git]] - degree 4, connects to 2 communities