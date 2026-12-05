---
source_file: "docs/refs/READING_LIST.md"
type: "rationale"
community: "Reference Rules and Papers"
location: "L1"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Reading-list rules: own words only, the sign convention of each paper, read status, phase it matters for

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No text or figures are copied from the papers

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]]
> **Reading list**
>
> Reference documents for the project (brief section 11). The PDFs live next to this file and are
> ignored by git. `sources.tsv` lists where each one came from and `tools/fetch_refs.py` re-downloads
> them. Documents that could not be retrieved are in `MISSING.md`.
>
> Everything below is written in my own words. No text or figures are copied from the papers.
>
> **Sign convention warning.** This project uses NEGATIVE inside (union = min). Each entry notes the
> paper's own convention where it matters, because several papers use the opposite one.
>
> **Status values.** *Read*: the whole paper was read. *Skimmed*: abstract, introduction, the
> sections relevant to us and the results were read. *Not read*: not opened beyond the title page.
>
> "Brief section 4" below means the literature claims listed in `PROJECT_BRIEF.md` section 4. Each
> entry says whether the paper confirms or contradicts them.
>
> **Phase names.** The "Phase it matters for" field uses the plan of brief version 2 (P1 to P6, C1 to
> C4, gate G1, M4 to M7, Q1 to Q5). Notes written during the first pass still use the first brief's
> names: M1 is now C1 (its non-sweep foundation moved into P2), M2 is now C2 (culling for imported
> faces is in P3), and M3 is now P3 plus gate G1. M4 to M7 are unchanged.
>
> ---
>
> **Second pass (brief version 2, STEP first)**
>
> What brief section 11 asked for and what was actually done, in December 2026.
>
> | Paper | Asked | Done in this pass |
> |---|---|---|
> | Hasegawa 2018 | read | Skimmed: the method, the results and the conclusions |
> | Kabaldin 2020 | read | Read in full (five pages) |
> | Barbier 2025, Hart 1996 | retry | Both retrieved from open copies and skimmed. Entries updated |
> | Dekkers 2004, Saye 2015, Farjana 2018, Van Hook 1986, the Kurfess deck | retry | Retried once, still refused. See `MISSING.md`. None of them blocks a Phase 1 or Phase 2 decision |
> | Spainhour 2026 | re-read | Re-read in depth |
> | Snyder 1992 | re-read | Re-read: range bounds, mean value forms, the uniqueness test, minimization |
> | Shapiro 2007 | re-read | Re-read: trimming and joining, and turning a B-rep into a Boolean expression |
> | Zhang 2025 | re-read | Keyword check only. Nothing new |
> | Keeter 2020, Pei 2026, Galin 2020, Museth 2021, Sifakis 2026 | re-read | Not re-read. Reviewed through the existing notes and keyword checks |
> | Bálint 2019, Ju 2002, Kobbelt 2001 | re-read | Not re-read. The existing notes stand |
> | New papers | up to 15 | Nine added, see "Added by Claude, second pass". Four of the nine are not read beyond the abstract |
>
> What the pass changed in the design is summarized in `docs/ARCHITECTURE.md` section 15.
>
> ---
>
> **Priority A**
>
> **Sullivan, Erdim, Perry, Frisken. High Accuracy NC Milling Simulation Using Composite Adaptively Sampled Distance Fields**
>
> - **Venue / year:** Computer-Aided Design 44 (2012) 522-536. Also MERL TR2012-025.
> - **Link:** https://merl.com/publications/docs/TR2012-025.pdf
> - **File:** `Sullivan-2012-CompositeADFMilling.pdf`
> - **Status:** Read.
> - **Phase it matters for:** Phase 2: C1 (the cusp test), C2 (culling and stock update), C3
>   (playback).
> - **Sign convention:** POSITIVE inside. Their union is max and their difference is
>   min(dA, -dB). Opposite to ours.
> - **Summary:** The workpiece is never sampled into a grid. Each octree cell near the surface holds
>   a short list of references to the analytic distance fields (the stock primitives and one swept
>
> *… 1293 more lines in the source.*

Open in VS Code: [docs/refs/READING_LIST.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1)
<!-- context:end -->

## Connections
- [[Never copy text or figures from a paper into code or docs]] - `references` [INFERRED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Reference_Rules_and_Papers