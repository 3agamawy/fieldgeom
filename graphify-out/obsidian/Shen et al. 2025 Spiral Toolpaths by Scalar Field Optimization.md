---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L718"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Shen et al. 2025: Spiral Toolpaths by Scalar Field Optimization

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Field-based toolpath and process planning
> **Shen, Xu, Qi, Zhang, Ding. Topology-Preserving Scalar Field Optimization for Boundary-Conforming Spiral Toolpaths on Multiply Connected Freeform Surfaces**
>
> - **Venue / year:** arXiv 2512.22502, 2025.
> - **Link:** https://arxiv.org/abs/2512.22502
> - **File:** `Shen-2025-SpiralToolpathsScalarField.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M5.
> - **Summary:** Toolpaths for finishing a freeform surface with holes are level sets of a scalar
>   field on the surface mesh, initialized by a conformal map and optimized for even spacing,
>   smoothness and boundary conformity. Validated by milling tests against an earlier method.
> - **What it means for our design:** A candidate published baseline for the 3-axis scallop-height
>   check in M5. It works on a surface mesh, so it is a finishing method and not a volumetric one.
>   Our certified cusp-height measurement from M1 is the tool to verify such paths.
> - **Brief section 4:** Consistent with the statement that field-based toolpaths in the sources
>   are surface-bound or planar.
>

Open in VS Code: [docs/refs/READING_LIST.md:718](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:718)
<!-- context:end -->

## Connections
- [[Karakoç 2024 SDF toolpath generator for additive manufacturing]] - `conceptually_related_to` [INFERRED]
- [[M5 curve tracing and 3D constant engagement (research risk)]] - `conceptually_related_to` [EXTRACTED]
- [[Measured by a certified branch-and-bound height search over ranges, not by sampling]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers