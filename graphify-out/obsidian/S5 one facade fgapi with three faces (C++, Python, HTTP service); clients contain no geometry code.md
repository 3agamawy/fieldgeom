---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L84"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_3
---

# S5: one facade fg::api with three faces (C++, Python, HTTP service); clients contain no geometry code

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | T9 | **Dependencies are declared in CMake and pinned by content hash. Nothing third-party is copied into the repository** | Keeps licences and versions explicit and honours the brief's rule about third-party code | Cheap |

Open in VS Code: [docs/DECISIONS.md:84](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:84)
<!-- context:end -->

## Connections
- [[Engine_1]] - `rationale_for` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [INFERRED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `semantically_similar_to` [INFERRED]
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_3