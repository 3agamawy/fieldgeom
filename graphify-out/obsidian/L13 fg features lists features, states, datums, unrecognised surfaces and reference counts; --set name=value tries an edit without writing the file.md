---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 53"
location: "L195"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_53
---

# L13: fg features lists features, states, datums, unrecognised surfaces and reference counts; --set name=value tries an edit without writing the file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L11 | **Every face of the shape is either in a feature (named by it, or under one of its makers) or listed as unrecognised.** An import starts with every face unrecognised. Recognising features in an import is not built | P2 criterion 28: nothing is left unaccounted for, and nothing is claimed that was not declared | Cheap |

Open in VS Code: [docs/DECISIONS.md:195](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:195)
<!-- context:end -->

## Connections
- [[features.cpp]] - `rationale_for` [INFERRED]
- [[fgmodel.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_53