---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "GoogleTest and Dependencies"
location: "L42"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/GoogleTest_and_Dependencies
---

# T9: dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T9 | **Dependencies are declared in CMake and pinned by content hash. Nothing third-party is copied into the repository** | Keeps licences and versions explicit and honours the brief's rule about third-party code | Cheap |

Open in VS Code: [docs/DECISIONS.md:42](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:42)
<!-- context:end -->

## Connections
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - `references` [INFERRED]
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [EXTRACTED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/GoogleTest_and_Dependencies