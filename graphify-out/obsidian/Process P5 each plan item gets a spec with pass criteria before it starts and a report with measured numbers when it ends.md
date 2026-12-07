---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 43"
location: "L117"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_43
---

# Process P5: each plan item gets a spec with pass criteria before it starts and a report with measured numbers when it ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |

Open in VS Code: [docs/DECISIONS.md:117](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:117)

Groups it belongs to:

- The evidence chain: a spec with criteria, tests first, independent references, a report with measured numbers: with [[Rule 1 tests before implementation]], [[Rule 3 references are independent, never the same code path]], [[Rule 5 a number in a document comes from a test or benchmark that was run]], [[What an item's report contains]]
<!-- context:end -->

## Connections
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Tests before implementation; every claim comes from a test or benchmark that was run]] - `references` [INFERRED]
- [[What an item's report contains]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_43