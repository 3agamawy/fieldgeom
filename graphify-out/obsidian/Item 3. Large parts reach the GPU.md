---
source_file: "docs/reports/P6.md"
type: "document"
community: "Community 275"
location: "L36"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_275
---

# Item 3. Large parts reach the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP6|docs/reports/P6.md]] › P6 report: hardening on real files
> **Item 3. Large parts reach the GPU**
>
> The GPU's memory while building, at most, and the time that building takes, one run each:
>
> | Part | Bricks | Before (`2bbc8dd9c`) | After |
> |---|---|---|---|
> | NIST ctc02 | 1,286 MB | 3,075 MiB, 0.828 s | 1,703 MiB, 0.909 s |
> | Twisted drill | 923 MB | 2,917 MiB, 0.676 s | 1,451 MiB, 0.624 s |
> | Worm screw | 817 MB | 2,412 MiB, 0.970 s | 1,175 MiB, 0.930 s |
> | Bevel gear | 686 MB | 2,360 MiB, 0.991 s | 1,157 MiB, 1.013 s |
> | Helical gear | 301 MB | 1,158 MiB, 0.284 s | 645 MiB, 0.285 s |
>
> **Why ctc02 did not fit in between.** Runs of 2026-12-10 said "no graphics card: out of memory".
> Neither the budget of item 1 (`fg_speed_check` has none) nor the freeform pieces caused it (the
> commit before item 3 builds it). The first try at item 3 did: buffers that grow by an eighth
> instead of a half. Near the end of a large build that holds the old and the new buffer at almost
> full size. It came to more than the 5 GB that `gentle` allowed, which counts the GPU's memory too.
> Now a large buffer grows where it is (decision G53) and the part needs less than before.
>

Open in VS Code: [docs/reports/P6.md:36](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P6.md:36)
<!-- context:end -->

## Connections
- [[P6 report hardening on real files]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_275