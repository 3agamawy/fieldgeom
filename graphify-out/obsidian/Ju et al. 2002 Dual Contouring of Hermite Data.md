---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reference Rules and Papers"
location: "L1066"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Ju et al. 2002: Dual Contouring of Hermite Data

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude
> **Ju, Losasso, Schaefer, Warren. Dual Contouring of Hermite Data**
>
> - **Venue / year:** SIGGRAPH 2002.
> - **Link:** https://www.cs.wustl.edu/~taoju/research/dualContour.pdf
> - **File:** `Ju-2002-DualContouringHermiteData.pdf`
> - **Status:** Skimmed (abstract and method outline).
> - **Phase it matters for:** Phase 1: P4 (meshes for the viewer). Phase 3: M7.
> - **Summary:** Places one mesh vertex per cell at the point that best fits the surface crossings
>   and normals found on the cell's edges, which reproduces sharp edges and corners, and extends
>   this to adaptive octrees without crack patching.
> - **What it means for our design:** The natural starting point for feature-preserving mesh
>   extraction in M7. Our evaluation API already returns what it needs (exact crossings with a
>   bound, and gradients taken from the active primitive). Because we also know which primitive
>   is active on each side of a crease, a feature vertex can be placed on the intersection of the
>   named primitives instead of by least squares. The method gives no error bound on the mesh, so
>   ours needs a separate certification pass using interval evaluation over each triangle.
>

Open in VS Code: [docs/refs/READING_LIST.md:1066](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1066)
<!-- context:end -->

## Connections
- [[Added by Claude (first pass)]] - `references` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `semantically_similar_to` [INFERRED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `conceptually_related_to` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reference_Rules_and_Papers