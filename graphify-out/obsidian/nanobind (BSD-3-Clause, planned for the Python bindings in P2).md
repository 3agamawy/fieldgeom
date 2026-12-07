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
> | Component | Version | Licence | Used by | Shipped with the library |
> |---|---|---|---|---|
> | GoogleTest | 1.18.0 (release archive, SHA-256 `6e3191c1...37d8b5`, full value in `tests/CMakeLists.txt`) | BSD-3-Clause | tests only | No |
> | pypdf | 7.2.0, in the local `.venv` | BSD-3-Clause | reading the reference PDFs | No |

Open in VS Code: [docs/DECISIONS.md:61](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:61)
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