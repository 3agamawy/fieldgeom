---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L486"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Galin et al. 2020: Segment Tracing Using Local Lipschitz Bounds

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Intervals and Lipschitz bounds
> **Galin, Guérin, Paris, Peytavie. Segment Tracing Using Local Lipschitz Bounds**
>
> - **Venue / year:** Computer Graphics Forum 39(2) (Eurographics 2020).
> - **Link:** https://diglib7.eg.org/bitstream/handle/10.1111/cgf13951/v39i2pp545-554.pdf
>   (bot-blocked for me; the file was fetched from an Internet Archive capture of the authors' HAL
>   copy, see `sources.tsv`)
> - **File:** `Galin-2020-SegmentTracing.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 1: P2 and P3 (ranges from a bound on the rate of change).
> - **Sign convention:** Their fields are not signed distances. Check before reusing any formula.
> - **Summary:** Bounds how fast the field can change along a piece of a ray, per primitive and per
>   operator, and uses that local bound to take longer safe steps than a single global bound
>   allows. Implemented on the GPU.
> - **What it means for our design:** A bound on the rate of change over a region is a cheaper
>   substitute for full interval evaluation: value at the centre plus or minus the bound times the
>   radius. Nodes that are not distance fields (blends, warps) can still take part in culling and
>   ray casting if they supply such a bound. The node interface therefore carries an optional
>   Lipschitz bound next to the distance class.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:486](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:486)
<!-- context:end -->

## Connections
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `cites` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers