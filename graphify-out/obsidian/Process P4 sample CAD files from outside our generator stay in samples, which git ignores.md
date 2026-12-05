---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Format Sources and Process"
location: "L115"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Format_Sources_and_Process
---

# Process P4: sample CAD files from outside our generator stay in samples/, which git ignores

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P4 | **Sample CAD files from anywhere but our own generator stay in `samples/`, which git ignores, and their terms are checked before use** | Brief section 7. Customer files may be confidential |

Open in VS Code: [docs/DECISIONS.md:115](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:115)
<!-- context:end -->

## Connections
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `semantically_similar_to` [INFERRED]
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `conceptually_related_to` [INFERRED]
- [[Verify the licence of sample STEP files and keep them out of git]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Format_Sources_and_Process