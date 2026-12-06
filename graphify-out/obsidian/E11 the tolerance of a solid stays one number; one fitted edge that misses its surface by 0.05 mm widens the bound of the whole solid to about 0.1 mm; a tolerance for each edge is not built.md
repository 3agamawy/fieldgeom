---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 120"
location: "L213"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_120
---

# E11: the tolerance of a solid stays one number; one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm; a tolerance for each edge is not built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E11 | **The tolerance of a solid stays one number.** Every answer within about four times that of the surface is a band round zero, everywhere on the solid | Kept as built in 2a. Measured on public files: one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm. A tolerance for each edge would keep it local. Not built | Medium |

Open in VS Code: [docs/DECISIONS.md:213](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:213)
<!-- context:end -->

## Connections
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - `references` [EXTRACTED]
- [[The widest certified bound comes from the files' own gaps one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_120