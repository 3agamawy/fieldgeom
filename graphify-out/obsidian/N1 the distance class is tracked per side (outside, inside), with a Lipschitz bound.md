---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 26"
location: "L94"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_26
---

# N1: the distance class is tracked per side (outside, inside), with a Lipschitz bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The material side of stock is exact, which one class per node would hide

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S9 | **Imported data is stored beside the project by content hash, not inside the graph** | The model file stays small and comparable as text, and revisions share data | Moderate |

Open in VS Code: [docs/DECISIONS.md:94](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:94)
<!-- context:end -->

## Connections
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `references` [INFERRED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_26