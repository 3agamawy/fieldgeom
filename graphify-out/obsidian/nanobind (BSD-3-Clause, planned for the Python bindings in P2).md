---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L60"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# nanobind (BSD-3-Clause, planned for the Python bindings in P2)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T11 | **Web stack, adopted when P4 starts: a C++ service with cpp-httplib and nlohmann/json, server-sent events for progress, and a browser UI in TypeScript with React, three.js and Vite** | One executable that also serves the UI, no Python runtime at a customer, permissive licences throughout. Reasons and alternatives are in `ARCHITECTURE.md` section 13.1 | Moderate. The protocol is the contrac …

Open in VS Code: [docs/DECISIONS.md:60](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:60)
<!-- context:end -->

## Connections
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - `references` [INFERRED]
- [[B3 Python packages for P2 go into the project's own .venv]] - `references` [EXTRACTED]
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - `references` [EXTRACTED]
- [[P2 criterion 19 Python equals C++ bit for bit]] - `references` [INFERRED]
- [[T6 Python bindings with nanobind]] - `references` [EXTRACTED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]
- [[U3 GoogleTest and nanobind are acceptable]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36