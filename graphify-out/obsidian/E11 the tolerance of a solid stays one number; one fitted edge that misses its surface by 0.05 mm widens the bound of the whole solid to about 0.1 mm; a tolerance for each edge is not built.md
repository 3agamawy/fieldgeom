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
> | E3 | **A B-spline curve is evaluated up to degree 16** (`kMaxCurveDegree`). Above it, and when a weight is not positive, a knot decreases or the data is missing, the edge is refused with its own reason | The intervals widen with the degree, and the kernel is tested up to degree 11 (criterion 30). A curve that is refused is said, never guessed | Cheap: one constant, and the test's range with it |

Open in VS Code: [docs/DECISIONS.md:213](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:213)
<!-- context:end -->

## Connections
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - `references` [EXTRACTED]
- [[The widest certified bound comes from the files' own gaps one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_167