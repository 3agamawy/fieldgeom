---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 38"
location: "L116"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_38
---

# Process P4: sample CAD files from outside our generator stay in samples/, which git ignores

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |

Open in VS Code: [docs/DECISIONS.md:116](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:116)
<!-- context:end -->

## Connections
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `semantically_similar_to` [INFERRED]
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `conceptually_related_to` [INFERRED]
- [[Verify the licence of sample STEP files and keep them out of git]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_38