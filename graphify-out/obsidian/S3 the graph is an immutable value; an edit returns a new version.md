---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L82"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_3
---

# S3: the graph is an immutable value; an edit returns a new version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No hidden state, safe across threads, old versions stay valid for diff and undo

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | Component | Version | Licence | Used by | Shipped with the library |
> |---|---|---|---|---|
> | GoogleTest | 1.18.0 (release archive, SHA-256 `6e3191c1...37d8b5`, full value in `tests/CMakeLists.txt`) | BSD-3-Clause | tests only | No |
> | pypdf | 7.2.0, in the local `.venv` | BSD-3-Clause | reading the reference PDFs | No |

Open in VS Code: [docs/DECISIONS.md:82](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:82)
<!-- context:end -->

## Connections
- [[Edits are commands on the field graph (undo, redo, history)]] - `conceptually_related_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_3