---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reference Rules and Papers"
location: "L1044"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Keeter 2018: Implicit kernels for solid modeling (libfive talk slides)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude
> **Keeter. Implicit kernels for solid modeling**
>
> - **Venue / year:** Talk slides, January 2018, author's site.
> - **Link:** https://www.mattkeeter.com/research/kernels.pdf
> - **File:** `Keeter-ImplicitKernelsSolidModeling.pdf`
> - **Status:** Skimmed (slide text only).
> - **Phase it matters for:** Phase 3: M7, and the review of libfive that the brief requires before
>   any external claim.
> - **Sign convention:** Negative inside, same as ours.
> - **Summary:** Design notes for the libfive kernel: shapes are trees of arithmetic operations,
>   deduplicated and simplified, flattened into tapes for evaluation, with interval evaluation used
>   to prune the tree per region. It lists "features are implicit" and the difficulty of working
>   with B-rep tools as the downsides.
> - **What it means for our design, and for the libfive/nTop check the brief asks for:** In the
>   material I could reach (these slides, the MPR paper, and search summaries of the libfive and
>   Fidget documentation and of nTop's public pages) interval arithmetic is used for pruning and
>   subdivision, meshing uses dual contouring with gradients to place vertices on sharp features,
>   and I found no stated certified error bound on distances or meshes and no mechanism for
>   persistent identity. The arithmetic-level tree has no notion of "which primitive". This is
>   weak evidence: no source code was reviewed and vendor documentation was not read in full. It
>   must be checked properly before any public claim of a differentiator.
>

Open in VS Code: [docs/refs/READING_LIST.md:1044](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1044)
<!-- context:end -->

## Connections
- [[Added by Claude (first pass)]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[libfive and nTop no certified distance bound and no persistent identity found (weak evidence)]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reference_Rules_and_Papers