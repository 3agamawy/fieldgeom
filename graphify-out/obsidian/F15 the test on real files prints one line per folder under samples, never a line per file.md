---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Explainer Pages"
location: "L158"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# F15: the test on real files prints one line per folder under samples/, never a line per file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |

Open in VS Code: [docs/DECISIONS.md:158](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:158)
<!-- context:end -->

## Connections
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Explainer_Pages