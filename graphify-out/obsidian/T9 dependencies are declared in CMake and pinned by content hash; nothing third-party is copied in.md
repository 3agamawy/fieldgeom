---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L42"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# T9: dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T8 | **`tools/build.ps1` is the entry point on Windows** | The compiler, CMake and Ninja are installed but not on PATH. The script finds them and changes nothing on the machine | Cheap |

Open in VS Code: [docs/DECISIONS.md:45](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:45)
<!-- context:end -->

## Connections
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - `references` [INFERRED]
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [EXTRACTED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping