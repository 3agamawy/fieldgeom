---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 3"
location: "L76"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Structure decisions (S1 to S9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | T1 | **CMake 3.24 or later, Ninja, CMake presets** | Already installed with the compiler. Presets make the MSVC and clang-cl builds one command each. 3.24 is the first version that lets a dependency be taken from the system or downloaded with one declaration | Cheap |

Open in VS Code: [docs/DECISIONS.md:76](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:76)
<!-- context:end -->

## Connections
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - `references` [EXTRACTED]
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - `references` [EXTRACTED]
- [[S3 the graph is an immutable value; an edit returns a new version]] - `references` [EXTRACTED]
- [[S4 line endings are LF, enforced by .gitattributes]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [EXTRACTED]
- [[S6 every change to a project is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `references` [EXTRACTED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [EXTRACTED]
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3