---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 270"
location: "L196"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_270
---

# L14: the outside check uses thirteen reference parts of SolidCraft under the MIT licence, built from our own primitives

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L3 | **The state of a feature is never stored. It is worked out from the field after every edit**: ok, changed, broken, not checked, waiting or missing, with what failed, where, and what to do. The worst finding gives the state | A stored state can be stale. `RFC 0024` of SolidCraft was the model for "what, where, remedy" (idea only) | Cheap |

Open in VS Code: [docs/DECISIONS.md:196](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:196)
<!-- context:end -->

## Connections
- [[SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered]] - `references` [EXTRACTED]
- [[The thirteen reference parts and their expected volumes and boxes come from SolidCraft's testsoracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there]] - `references` [EXTRACTED]
- [[U21 pass criteria 23 to 29 confirmed on 2026-12-05]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_270