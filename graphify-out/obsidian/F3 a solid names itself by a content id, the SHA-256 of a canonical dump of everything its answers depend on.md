---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L147"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_225
---

# F3: a solid names itself by a content id, the SHA-256 of a canonical dump of everything its answers depend on

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R1 | **Who reports a fault: the instance where it is found. What depends on it reports `step.unusable`.** Error: something in a returned solid is wrong or missing, or the file is damaged. Warning: shape-like content that is not converted, or something suspicious. Info: a skip that is by design | One fault gives one message at the place to look, and the severity says whether the solid can be trus …

Open in VS Code: [docs/DECISIONS.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:147)
<!-- context:end -->

## Connections
- [[face_set.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_225