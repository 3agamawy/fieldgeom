---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 173"
location: "L116"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_173
---

# Process P4: sample CAD files from outside our generator stay in samples/, which git ignores

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | S7 | **The STEP reader produces neutral B-rep data (`fg::brep`) and knows nothing about fields. The kernel knows nothing about STEP** | A second CAD format is a second importer. The reader can be tested without the kernel | Moderate |

Open in VS Code: [docs/DECISIONS.md:116](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:116)
<!-- context:end -->

## Connections
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `semantically_similar_to` [INFERRED]
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `conceptually_related_to` [INFERRED]
- [[Verify the licence of sample STEP files and keep them out of git]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_173