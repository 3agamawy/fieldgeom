---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Format Sources and Process"
location: "L95"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Format_Sources_and_Process
---

# Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader
> **3. Sources for the format**
>
> The ISO standards are paywalled and their text is not copied. First task of P1: confirm that each
> source below is available and may be used as intended, and record the result in
> `docs/DECISIONS.md`. Whatever cannot be obtained goes into `docs/OPEN_QUESTIONS.md`.
>
> | Source | Used for | Status |
> |---|---|---|
> | EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as shipped in the STEPcode repository | entity names, attribute order | **verified 2026-12-03.** The reader's entity table is checked against all four by `tools/express_attrs.py` |
> | A publicly hosted committee draft of the exchange-file format, third edition | the syntax | read for facts on 2026-12-03. No text is copied |
> | PDM Schema Usage Guide, release 4.3, from the implementor forum | how assemblies and placements are written | read on 2026-12-03 |
> | NIST PMI test cases: 33 STEP files (AP203 and AP242, several CAD systems) | real exporter output | downloaded 2026-12-03. NIST states they "can be used without any restrictions". Kept in `samples/`, never committed |
> | Test-round files of the implementor forum found in the STEPcode repository (OpenCascade, I-DEAS, CoCreate, CATIA V5) | real exporter output, one assembly | downloaded 2026-12-03. No terms stated: local reading tests only |
> | Your files in `samples/step/` | the files that matter | **the folder is empty today** |
>

Open in VS Code: [docs/specs/P1.md:95](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:95)
<!-- context:end -->

## Connections
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `references` [INFERRED]
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - `references` [INFERRED]
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - `references` [INFERRED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [INFERRED]
- [[The ISO STEP standards are paywalled do not copy their text]] - `references` [INFERRED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]
- [[express_attrs.py]] - `references` [EXTRACTED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Format_Sources_and_Process