---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 110"
location: "L171"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_110
---

# H4: the JSON reader is our own, limited to 64 MiB and 64 levels of nesting

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R8 | **`fg view` writes one page that holds its data as JSON in inert script blocks, with every "<" escaped, and builds all text with `textContent`** | A name inside an uploaded file must not be able to run as script in the page. Tested with a hostile name | Cheap |

Open in VS Code: [docs/DECISIONS.md:171](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:171)
<!-- context:end -->

## Connections
- [[parse_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_110