---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Reference Rules and Papers"
location: "L1333"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Brief section 4, claim by claim: confirmed, confirmed in part, or narrowed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list
> **Brief section 4, claim by claim**
>
> Claims as worded in brief version 2.
>
> | Claim in the brief | Result |
> |---|---|
> | Sullivan 2012: cusp accuracy near float precision on one CPU core | Confirmed. About 4 nm, read from a rendered depth buffer. Precision type not stated |
> | Sullivan 2012: 25-ray culling differed from a 625-ray reference by up to 2 um | Confirmed. The counts are per direction |
> | Hasegawa 2018: Boolean operations about 1.4% of runtime; swept-volume creation 59.8%, of which 94% is distance sampling, so about 56% of the total | Confirmed for the one case the paper profiles (2048 cells per side, one CPU). The 56% is derived, as the brief says |
> | Schnös 2021: about 25x (big tool) and 18x (small tool) on a Tesla V100 over sequential CPU code; about 1.8x on a laptop GPU; 0.66x on one small part | Confirmed against the paper's two timing tables. The times give 62.54 s / 2.55 s = 24.5, 34.61 s / 1.82 s = 19.0 (the paper's text says about 18), 62.54 s / 33.99 s = 1.8 and 0.40 s / 0.61 s = 0.66 |
> | Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps | Confirmed (Kurfess 2018) |
> | Keeter MPR: intervals over a hierarchy with a per-region expression; C0 only; no distance exactness | Confirmed |
> | Pei 2026: per-query certificates that can return Unknown; proves hard union only | Confirmed |
> | B-rep to field: BR-DF is approximate and ML-focused; the winding-number paper addresses inside/outside; neither gives certified distance | Confirmed for both (Zhang 2025, Spainhour 2026). Exact distance to trimmed analytic faces is our own work |
> | libfive and nTop: what they do for error bounds and persistent identity | Partly checked. Nothing found for either. Evidence is weak, see the Keeter slides entry |
> | R-functions give smoother Booleans with guaranteed differential properties | Confirmed (Shapiro 2007). The "notes" file is the Acta Numerica survey itself |
> | Constant-engagement toolpaths only in 2D/2.5D (Ibaraki, Jacso) | Confirmed for both papers |
> | Dutta 2025 shows sampled, unguaranteed field-based 5-axis roughing layers; volumetric toolpaths with certified bounds or engagement control are not established in the sources found | Agrees with the reading. This is the narrower wording the first pass asked for |
> | PARC: C-space accessibility by FFT convolution on voxels | Confirmed |
> | PARC: A*/IDA* over Boolean plans | Confirmed across two papers: A* in the 2018 paper, IDA* in Harabin and Behandish 2022 |
> | No distance-field CMM prior work was found | Nothing in the listed papers contradicts it. No further search was done |

Open in VS Code: [docs/refs/READING_LIST.md:1333](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1333)
<!-- context:end -->

## Connections
- [[Literature context, as verified against the papers (brief section 4)]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reference_Rules_and_Papers