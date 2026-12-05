---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Reading List Papers"
location: "L888"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Papers the brief expected to be local already

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list
> **Papers the brief expected to be local already**
>
> None of the six was in `docs/refs/` when the work started. Sullivan 2012 is in priority A. For
> three of the others an open copy was found. The last two, Hasegawa 2018 and Kabaldin 2020, were
> supplied by the user before the second pass.
>
> **Frisken, Perry, Rockwood, Jones. Adaptively Sampled Distance Fields: A General Representation of Shape for Computer Graphics**
>
> - **Venue / year:** SIGGRAPH 2000. MERL TR2000-15.
> - **Link:** https://www.merl.com/publications/docs/TR2000-15.pdf
> - **File:** `Frisken-2000-AdaptivelySampledDistanceFields.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 1: P3 (what a sampled brick may and may not be used for).
> - **Summary:** Samples a distance field into an octree whose cells are refined until
>   reconstruction from the cell's corner samples is within a tolerance of the true field.
> - **What it means for our design:** This is the sampled cache that the brief calls "ADF/bricks".
>   Its error control is a measured tolerance at test points, not a bound, and interpolation from
>   corner samples cannot be bounded across a crease. So sampled bricks can only serve where a
>   bound is available (for example far from the surface, as a lower bound), and cells near the
>   surface evaluate the analytic expression. That is the split the architecture adopts.
> - **Brief section 4:** No claim concerns it.
>
> **Frisken, Perry. Designing with Distance Fields**
>
> - **Venue / year:** SIGGRAPH 2006 course notes. MERL TR2006-054.
> - **Link:** https://www.merl.com/publications/docs/TR2006-054.pdf
> - **File:** `Frisken-2006-DesigningWithDistanceFields.pdf`
> - **Status:** Skimmed (abstract only).
> - **Phase it matters for:** Phase 3: M7.
> - **Summary:** An overview of distance fields in digital design, from their early use for offsets,
>   rounds and fillets to freeform sculpting with adaptively sampled fields.
> - **What it means for our design:** Using distance fields for offsets and fillets in CAD is old.
>   Any CAD-side differentiator has to be the certified bound and the persistent identity, not the
>   representation.
> - **Brief section 4:** Consistent with "field-based modeling already exists".
>
> **Karakoç. A Toolpath Generator Based on Signed Distance Fields and Clustering Algorithms for Optimized Additive Manufacturing**
>
> - **Venue / year:** Journal of Manufacturing and Materials Processing 8(5), 199, 2024. Open
>   access.
> - **Link:** https://doi.org/10.3390/jmmp8050199
> - **File:** `Karakoc-2024-SDFToolpathGeneratorAM.pdf`
> - **Status:** Skimmed (abstract only).
> - **Phase it matters for:** None in particular. Background.
> - **Summary:** Builds infill toolpaths for filament printing from a signed distance field of each
>   layer, groups the path points into clusters and orders the clusters to shorten travel.
> - **What it means for our design:** Little. It is planar and additive. It is one more example of
>   level sets of a distance field used directly as toolpaths.
> - **Brief section 4:** No claim concerns it.
>
> **Hasegawa, Rosso, Tsuzuki. Interactive CNC simulation using distance fields**
>
> - **Venue / year:** International Journal of Computer Integrated Manufacturing, published online
>   30 June 2018.
> - **Link:** https://doi.org/10.1080/0951192X.2018.1481298 (paywalled; the copy was supplied by the
>   user)
> - **File:** `Hasegawa-2018-InteractiveCNCSimulationDistanceFields.pdf`
> - **Status:** Skimmed (the swept-volume and Boolean method, the results and the conclusions).
> - **Phase it matters for:** Phase 2: C3 (playback) and gate G1 (a sampled-field CPU baseline and
>   the accuracy class it lives in).
>
> *… 39 more lines in the source.*

Open in VS Code: [docs/refs/READING_LIST.md:888](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:888)
<!-- context:end -->

## Connections
- [[Frisken et al. 2000 Adaptively Sampled Distance Fields]] - `references` [EXTRACTED]
- [[Frisken, Perry 2006 Designing with Distance Fields]] - `references` [EXTRACTED]
- [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]] - `references` [EXTRACTED]
- [[Kabaldin, Shatagin 2020 AI and cyberphysical machining systems]] - `references` [EXTRACTED]
- [[Karakoç 2024 SDF toolpath generator for additive manufacturing]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers