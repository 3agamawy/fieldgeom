---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L711"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Certify::Exact: a failed check escalates to a branch-and-bound closest-point search

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> - The siblings are evaluated at `q` with the expression that is valid **at `q`**, not the pruned
>   expression of the region that contains `p`.
> - A tie at `q` fails the check. Coincident and tangent surfaces therefore report bound-only. Parts
>   of an assembly that touch are the common case (section 4.9).
> - For a face-set leaf the position error of `q` includes the leaf's tolerance term.
>
> With `Certify::Exact` a failed check escalates to a branch-and-bound closest-point search over the
> cache (Snyder 1992 is the template), which either returns a certified distance within the requested
> tolerance or stops at its budget and returns the best bound.

Open in VS Code: [docs/ARCHITECTURE.md:807](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:807)
<!-- context:end -->

## Connections
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `cites` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293