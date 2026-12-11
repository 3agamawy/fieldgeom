---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Community 2"
location: "L1057"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_2
---

# libfive and nTop: no certified distance bound and no persistent identity found (weak evidence)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude › Keeter. Implicit kernels for solid modeling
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

Open in VS Code: [docs/refs/READING_LIST.md:1057](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1057)
<!-- context:end -->

## Connections
- [[D3 the review of libfive and nTop is still owed before M7]] - `references` [INFERRED]
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - `references` [INFERRED]
- [[Keeter 2018 Implicit kernels for solid modeling (libfive talk slides)]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_2