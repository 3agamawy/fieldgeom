---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L197"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# L15: a new module, feature (fg::feature), above eval and beside query in the layering

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L7 | **A face name is (feature, role, number) and holds where the face comes from now (node, face).** Rebuilding a feature from other nodes keeps its names and moves their origins, in one command | Whatever refers to "the wall of H1" still finds it after the hole became a counterbored one | Medium |

Open in VS Code: [docs/DECISIONS.md:197](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:197)
<!-- context:end -->

## Connections
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3