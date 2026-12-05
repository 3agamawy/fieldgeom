---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L49"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Sullivan et al. 2012: High Accuracy NC Milling Simulation Using Composite ADFs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Sullivan, Erdim, Perry, Frisken. High Accuracy NC Milling Simulation Using Composite Adaptively Sampled Distance Fields**
>
> - **Venue / year:** Computer-Aided Design 44 (2012) 522-536. Also MERL TR2012-025.
> - **Link:** https://merl.com/publications/docs/TR2012-025.pdf
> - **File:** `Sullivan-2012-CompositeADFMilling.pdf`
> - **Status:** Read.
> - **Phase it matters for:** Phase 2: C1 (the cusp test), C2 (culling and stock update), C3
>   (playback).
> - **Sign convention:** POSITIVE inside. Their union is max and their difference is
>   min(dA, -dB). Opposite to ours.
> - **Summary:** The workpiece is never sampled into a grid. Each octree cell near the surface holds
>   a short list of references to the analytic distance fields (the stock primitives and one swept
>   volume per tool move) that shape the surface inside that cell, and the surface is evaluated from
>   those fields directly with min/max.
> - **What it means for our design:**
>   - It is the closest prior art to our core idea. Their per-cell reference list is the same thing
>     as a per-region simplified expression. Our cache should be understood as that structure with
>     guaranteed, not sampled, culling.
>   - The swept-volume distance is computed by the inverted trajectory: follow the query point in
>     the tool's own frame and take the smallest distance between that curve and the stationary
>     tool. The curve is a segment for linear moves, an arc for arc moves, and they approximate it
>     for 5-axis moves and minimize numerically. This is the first sweep method we implement (M1 for
>     linear moves, M4 for 5-axis).
>   - They say plainly that min/max composition is only a true distance on the composite surface
>     and approximate elsewhere, and they accept that because they only want the surface. We need
>     more (offsets, clearance, probe contact), which is why our nodes track EXACT / LOWER BOUND.
>   - Their culling keeps only the fields that contribute to the surface inside a cell and finds
>     them by casting a 5 x 5 grid of rays from three cell faces. They state themselves that no
>     sampling rate can guarantee this, and they add a consistency check at cell corners as a
>     partial repair. Their cell/surface intersection test is also a heuristic. Both are places
>     where interval evaluation gives a guarantee they do not have.
>   - Cells are subdivided by count: split when a cell references more than a set number of fields
>     (they found 4 to work well) and is not yet at maximum depth. We adopt the same rule for the
>     cache, with the count as a tunable.
>   - Each surface patch is traceable to the tool move that cut it, and they show this as a
>     false-colour rendering. This is prior art for manufacturing provenance. Design-side identity
>     that survives edits is not addressed.
>   - Their reported weakness is rendering cost, which grows with the square of the number of
>     fields in a cell. Simulation and rendering both ran on one CPU core. They describe a GPU
>     version as hard because of how their editing algorithm works.
> - **Brief section 4, verified:**
>   - "Cusp accuracy near float precision on a single CPU core": **confirmed.** The test is the
>     same one as our M1 (cube, 4 mm ball-end mill, parallel passes 100 um apart, expected cusp
>     0.625 um). They report the cusp height correct to about 4 nm and attribute the residual to
>     floating-point precision. The run used one core of a 3 GHz Core 2 Quad. Two cautions for our
>     spec: the height was read off a row of a rendered depth buffer, so it is a measurement and
>     not a certified bound, and the paper does not say whether single or double precision was
>     used.
>   - "Sampled culling (25 rays) differed from a 625-ray reference by up to 2 um": **confirmed**,
>     with one precision. The counts are rays per direction (three directions, so 75 and 1875 rays
>     in total). Against the 625-per-direction reference the default gave height differences with
>     a mean of 47 nm, a standard deviation of 162 nm and a maximum of 2 um. 361 and 625 rays per
>     direction gave identical results.
> - **Other numbers worth keeping (as reported):** Noh-mask job with 634,004 cutter locations in
>   three programs, simulated in 0.21, 3.8 and 16.9 minutes using 11.1, 15.8 and 47.3 MB, with a
>   333 um minimum cell. A 5-axis impeller job of about 650,000 moves took 12 minutes. A sampled ADF
>   would need cells under 91 um for 1 um error on a 4 mm sphere and under 24 um to resolve the
>   cusp between passes. These are useful yardsticks for the M2 workload of 500,000 cutter
>   locations.
>

Open in VS Code: [docs/refs/READING_LIST.md:49](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:49)
<!-- context:end -->

## Connections
- [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]] - `semantically_similar_to` [INFERRED]
- [[Inverted trajectory the swept field is the smallest tool distance over the motion]] - `cites` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[Measured by a certified branch-and-bound height search over ranges, not by sampling]] - `cites` [EXTRACTED]
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `conceptually_related_to` [INFERRED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[Subdivision a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow]] - `cites` [EXTRACTED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `conceptually_related_to` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers