---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L53"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T6 | **Python bindings: nanobind** | Smaller and faster-compiling than pybind11, with direct support for exchanging arrays without copies, including arrays on a GPU, which fits the batch API. BSD-3-Clause. Used from P2 | Moderate once bindings exist |

Open in VS Code: [docs/DECISIONS.md:53](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:53)
<!-- context:end -->

## Connections
- [[A project-local .venv holding pypdf, ignored by git]] - `references` [INFERRED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36