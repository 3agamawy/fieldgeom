---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 137"
location: "L211"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_137
---

# Pass criteria 23 to 29 for the additions, confirmed on 2026-12-05

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **10. Pass criteria for the additions**
>
> What must be true before the shape file and the feature layer count as working. **Confirmed by you
> on 2026-12-05** (U21): they are built until all pass.
>
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 23 | Shape file | a saved shape reads back as the same shape | save, load, save gives the same bytes; the loaded graph probes bit-identical to the one built in code; every damaged or unknown input is refused with a message that names the problem |
> | 24 | Slices | what the picture shows is what the probe says | every sampled slice value equals the probe at the same point, bit for bit |
> | 25 | The hole test | the feature layer survives an edit | a 40 x 30 x 12 block minus a 10 mm through hole declared as a hole feature: on the wall the distance is 0 within its bound and the id leads to the feature; on the axis it is 5. Change the diameter to 20: the wall is at radius 10, feature and face names are unchanged, results far from the hole are bit-identical. Undo gives the first versio …
> | 26 | The hole that is too wide | an edit that changes what a feature is gets noticed | a centred 35 mm hole in the 30 mm wide block: the feature reports broken or changed with the reason, never ok |
> | 27 | Names and status | a reference is never silently moved to something else | suppress a maker: waiting; delete it: missing; rebuild a plain hole as a counterbored one: "wall" still resolves. Count how every reference was resolved: found by guess is zero |
> | 28 | Coverage | every surface leads somewhere | on the test models each face is either in a named feature or listed as unrecognised; none is in neither |
> | 29 | Outside check | volumes agree with answers that are not mine | about a dozen reference parts from SolidCraft (MIT OR Apache-2.0, with its notice), built as shape files: volume from 1,000,000 seeded points within four standard errors of their value |
>
> Reported without a gate: how often touching faces gave bound-only results in 25; and, on the local
> SolidCraft STEP files, the true box where the box of edges is too small, and inside against outside
> on the two cone-band parts of known volume.
>

Open in VS Code: [docs/specs/P2.md:211](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:211)
<!-- context:end -->

## Connections
- [[P2 criterion 23 a saved shape reads back as the same shape]] - `references` [EXTRACTED]
- [[P2 criterion 24 every sampled slice value equals the probe at the same point, bit for bit]] - `references` [EXTRACTED]
- [[P2 criterion 25, the hole test a 40 x 30 x 12 block minus a 10 mm through hole; the feature layer survives an edit]] - `references` [EXTRACTED]
- [[P2 criterion 26 a hole that is too wide is noticed]] - `references` [EXTRACTED]
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - `references` [EXTRACTED]
- [[P2 criterion 28 coverage, every surface leads somewhere]] - `references` [EXTRACTED]
- [[P2 criterion 29, the outside check volumes of about a dozen SolidCraft reference parts within four standard errors]] - `references` [EXTRACTED]
- [[U21 pass criteria 23 to 29 confirmed on 2026-12-05]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_137