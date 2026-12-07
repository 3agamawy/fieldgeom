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
> | L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |

Open in VS Code: [docs/DECISIONS.md:197](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:197)
<!-- context:end -->

## Connections
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3