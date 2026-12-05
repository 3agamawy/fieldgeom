---
source_file: "docs/specs/C1.md"
type: "rationale"
community: "Reading List Papers"
location: "L41"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Measured by a certified branch-and-bound height search over ranges, not by sampling

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Stricter than Sullivan 2012, where the height was read off a rendered depth buffer

> [!quote] [[specsC1|docs/specs/C1.md]] › C1 specification (formerly M1): closed-form cusp test and property tests › The cusp test
> **How it is measured.** Not by sampling. A branch-and-bound search over the region uses the range
> function of the stock field: a box is certainly air when its range is entirely positive and
> certainly material when entirely negative. The search keeps a certified upper and lower bound on
> the highest surface point and splits the boxes that could still contain it until the two bounds are
> closer than the requested tolerance. The result is an enclosure `[lo, hi]` that contains the true
> height. The reported value is its midpoint and the reported bound is its half-width.

Open in VS Code: [docs/specs/C1.md:41](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md:41)
<!-- context:end -->

## Connections
- [[Shen et al. 2025 Spiral Toolpaths by Scalar Field Optimization]] - `conceptually_related_to` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `conceptually_related_to` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Reading_List_Papers