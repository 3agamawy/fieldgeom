---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L153"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_167
---

# F9: jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |

Open in VS Code: [docs/DECISIONS.md:166](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:166)
<!-- context:end -->

## Connections
- [[As built in step 2 the facade is interface 0.2.0 and there is no Project yet]] - `references` [INFERRED]
- [[EvalJob]] - `rationale_for` [INFERRED]
- [[LoadJob]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_167