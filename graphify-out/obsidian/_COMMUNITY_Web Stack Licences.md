---
type: community
members: 10
---

# Web Stack Licences

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 7
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 3
<!-- context:end -->

## Members
- [[A C++ service, not a Python one]] - rationale - docs/ARCHITECTURE.md
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - concept - docs/DECISIONS.md
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - concept - docs/ARCHITECTURE.md
- [[Server-sent events, not WebSockets]] - rationale - docs/ARCHITECTURE.md
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - rationale - docs/DECISIONS.md
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - rationale - docs/DECISIONS.md
- [[Third-party components in use and planned, with their licences]] - concept - docs/DECISIONS.md
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - concept - docs/DECISIONS.md
- [[cpp-httplib (MIT, planned for the service in P4)]] - concept - docs/DECISIONS.md
- [[nlohmannjson (MIT, planned for the service and the project file)]] - concept - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Web_Stack_Licences
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 3 edges to [[_COMMUNITY_Tooling Decisions]]
- 2 edges to [[_COMMUNITY_GoogleTest and Dependencies]]
- 2 edges to [[_COMMUNITY_Python Bindings Plan]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]

## Top bridge nodes
- [[Third-party components in use and planned, with their licences]] - degree 9, connects to 4 communities
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - degree 12, connects to 2 communities
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - degree 7, connects to 2 communities
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - degree 4, connects to 2 communities