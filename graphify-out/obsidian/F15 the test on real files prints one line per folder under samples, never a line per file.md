---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 96"
location: "L159"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_96
---

# F15: the test on real files prints one line per folder under samples/, never a line per file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |

Open in VS Code: [docs/DECISIONS.md:159](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:159)
<!-- context:end -->

## Connections
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_96