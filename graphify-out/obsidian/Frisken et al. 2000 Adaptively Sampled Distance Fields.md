---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L894"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Frisken et al. 2000: Adaptively Sampled Distance Fields

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Papers the brief expected to be local already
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

Open in VS Code: [docs/refs/READING_LIST.md:894](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:894)
<!-- context:end -->

## Connections
- [[ADF  brick cache (sparse adaptive structure, derived)]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `conceptually_related_to` [EXTRACTED]
- [[Papers the brief expected to be local already]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers