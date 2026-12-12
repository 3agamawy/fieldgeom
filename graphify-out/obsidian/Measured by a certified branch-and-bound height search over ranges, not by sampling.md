---
source_file: "docs/specs/C1.md"
type: "rationale"
community: "Community 2"
location: "L41"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_2
---

# Measured by a certified branch-and-bound height search over ranges, not by sampling

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Stricter than Sullivan 2012, where the height was read off a rendered depth buffer

> [!quote] [[specsC1|docs/specs/C1.md]] › C1 specification (formerly M1): closed-form cusp test and property tests › The cusp test
> | Item | Value |
> |---|---|
> | Stock | cube, 20 mm on a side, occupying [0, 20] on each axis (the brief fixes "a cube", the size is my proposal) |
> | Tool | ball-end mill, radius R = 2 mm, as a revolved 2D profile (a quarter circle and a straight flank), axis along +z |
> | Moves | 41 parallel linear moves along +x, from x = -4 to x = 24, at y = 8.0, 8.1, ..., 12.0 (spacing s = 0.1 mm = 100 um) |
> | Depth | tool tip at z = 19, one millimetre below the top face |
> | Model | stock = cube minus the union of the 41 swept tools, exactly as in the architecture |
> | Measured | the highest point of the machined surface over the region x in [5, 15], y in [9, 11], minus the tip height 19. The region holds 20 cusps and stays clear of the first and last moves and of the ends of the moves |
> | Expected | R - sqrt(R^2 - (s/2)^2) = 0.000625097686779504 mm, that is 0.6251 um (evaluated with 40-digit decimal arithmetic) |
>
> **How it is measured.** Not by sampling. A branch-and-bound search over the region uses the range
> function of the stock field: a box is certainly air when its range is entirely positive and
> certainly material when entirely negative. The search keeps a certified upper and lower bound on
> the highest surface point and splits the boxes that could still contain it until the two bounds are
> closer than the requested tolerance. The result is an enclosure `[lo, hi]` that contains the true
> height. The reported value is its midpoint and the reported bound is its half-width.

Open in VS Code: [docs/specs/C1.md:61](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md:61)
<!-- context:end -->

## Connections
- [[Shen et al. 2025 Spiral Toolpaths by Scalar Field Optimization]] - `conceptually_related_to` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `conceptually_related_to` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_2