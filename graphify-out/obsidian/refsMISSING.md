---
source_file: "docs/refs/MISSING.md"
type: "paper"
community: "Reference Rules and Papers"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# refs/MISSING.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/refs/MISSING.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/MISSING.md) · 40 lines

Recent commits:

- 2026-12-04 · `ade89c4` · docs: two references retrieved in a third try; four still missing
- 2026-12-03 · `a804584` · Record the second reading pass
- 2026-12-03 · `c125a6c` · Add reading list and list of missing references

### Full text

#### Missing reference documents

Documents from brief section 11 that are not in `docs/refs/`, with the reason. If you have a copy,
put it in `docs/refs/` under the suggested name and it will be picked up at the next reading pass.

Only the links in the brief and legitimate open copies (arXiv, publisher open access, author or
institution pages) were used. No paywall was bypassed and no shadow library was used.

**State on 2026-12-04, after a third try:** four documents are still missing. **None of them blocks
a decision in Phase 1 or Phase 2.** The table says when each one starts to matter. Three of the
four are free to read and refuse only automated clients.

Resolved since the first pass: Hasegawa 2018 and Kabaldin 2020 were supplied by you and are read.
Barbier 2025 and Hart 1996 were found as open copies and are read. Saye 2015 was found on the
author's own page in the third try and is not read yet. All five have entries in `READING_LIST.md`
and lines in `sources.tsv`.

##### Still missing

| Document | Suggested file name | Result of the last try | Where to get it | When it matters |
|---|---|---|---|---|
| Kurfess et al., "Converting Multi-Axis Machine Tools into Subtractive 3D Printers by using Intelligent Discrete Geometry Data Structures" (a project slide deck) | `Kurfess-SubtractivePrinters.pdf` | The host still rejects automated requests ("Request Rejected"), and so does its archive site | Open the brief's link in a browser: https://cps-vo.org/sites/cps-vo.org/files/cpsvo_file_nodes/Converting_Multi-Axis_Machine_Tools_into_Subtractive_3D_Printers_by_using_Intelligent_Discrete_Geometry_Data_Structures.pdf | Gate G1, as context for the voxel baseline. The two Georgia Tech papers that were read cover the same system |
| Van Hook, "Real-time shaded NC milling display", SIGGRAPH 1986 | `VanHook-1986-RealTimeShadedNCMilling.pdf` | The publisher refuses automated requests (HTTP 403). It announced in 2022 that its articles from 1951 to 2000 are free to read and download, so this one should open in a browser (not verified). No other open copy found | https://dl.acm.org/doi/pdf/10.1145/15886.15887 | Never critical. Historical background for dexel methods |
| Dekkers, van Overveld, Golsteijn, "Combining CSG modeling with soft blending using Lipschitz-based implicit surfaces", The Visual Computer 20(6), 2004 | `Dekkers-2004-LipschitzSoftBlending.pdf` | The publisher serves only its paywalled page. The university's research portal lists the paper without a file. An aggregator page refuses automated requests, so whether it holds a copy is not known | https://doi.org/10.1007/s00371-002-0198-3 | M7, before the blend nodes are designed |
| Farjana, Han, "Mechanisms of Persistent Identification of Topological Entities in CAD Systems: A Review", Alexandria Engineering Journal 57(4), 2018 | `Farjana-2018-PersistentIdentificationReview.pdf` | Open access. The publisher and a university research portal both hold the publisher's version, and both refuse automated download (HTTP 403) | https://researchers.mq.edu.au/files/100931773/Publisher_version_open_access_.pdf or https://doi.org/10.1016/j.aej.2018.01.007 | M7, before the naming of split faces is designed. It would also inform how face identity is kept when a customer re-exports an edited STEP file |

The Kurfess deck, Van Hook and Farjana sit on sites that refuse only automated clients, so they
should open in an ordinary browser (not verified). Dekkers is paywalled at the publisher: it needs
a library, a purchase or a copy from the authors. Saving a copy into `docs/refs/` under the name
above is all that is needed.

##### Looked for and not retrieved

Two papers were candidates for the "added by Claude" list in the second pass. Barill and others,
"Fast Winding Numbers for Soups and Clouds" (SIGGRAPH 2018), was retrieved in the third try and now
has an entry in `READING_LIST.md`. The other is still open and is not in `READING_LIST.md`:

| Document | Reason | Consequence |
|---|---|---|
| A 2011 paper by Krishnamurthy, McMains and co-authors on GPU minimum distance and clearance queries | No open copy found, also not on 2026-12-04 | None before P5. The group's open 2009 paper was retrieved in its place |
<!-- context:end -->

## Connections
- [[A 2011 paper on GPU minimum distance and clearance queries (no open copy found)]] - `references` [EXTRACTED]
- [[Barill et al. 2018 Fast Winding Numbers for Soups and Clouds]] - `references` [EXTRACTED]
- [[Download rules open sources only, no paywall bypass, no shadow libraries]] - `references` [EXTRACTED]
- [[Four reference documents are still missing on 2026-12-04; none blocks a Phase 1 or Phase 2 decision]] - `references` [EXTRACTED]
- [[Resolved since the first pass Hasegawa, Kabaldin, Barbier, Hart, Saye]] - `references` [EXTRACTED]
- [[Three of the four are free to read and refuse only automated clients; Dekkers is paywalled]] - `references` [EXTRACTED]
- [[referencesREADME]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reference_Rules_and_Papers