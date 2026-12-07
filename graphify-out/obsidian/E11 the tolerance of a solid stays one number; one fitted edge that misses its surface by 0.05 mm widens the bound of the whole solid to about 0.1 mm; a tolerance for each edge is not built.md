---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L213"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_167
---

# E11: the tolerance of a solid stays one number; one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm; a tolerance for each edge is not built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E9 | **The parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first one** (`parameter_of`) | Found by a public regression file: a vertex just before the seam was read as the start, both edges of a rim became the whole curve, and 31 points of one file had the wrong side. Our own fixture `sphere_bands_split_at_seam.stp` holds the ca …

Open in VS Code: [docs/DECISIONS.md:213](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:213)
<!-- context:end -->

## Connections
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - `references` [EXTRACTED]
- [[The widest certified bound comes from the files' own gaps one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_167