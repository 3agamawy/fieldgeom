---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Fixture Shell Emission"
location: "L152"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# P1 pass criteria (twelve checks)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader
> **7. Proposed pass criteria**
>
> **What is being decided:** whether these twelve checks are the right definition of "the STEP reader
> works". **If you say yes,** P1 is built until all of them pass and the P1 report shows each with its
> measured result. **If you say no,** tell me which to add, drop or tighten, and P1 is built against
> the changed list.
>
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 1 | Exchange-file parsing | every kind of token and instance the format allows is read correctly | each syntax test file gives exactly the expected instance table |
> | 2 | Damaged input | broken files are reported, not crashed on | each damaged file gives the expected diagnostic with the right line number. 10,000 randomly corrupted copies of valid files cause no crash and no hang |
> | 3 | Geometry | the surfaces, curves and points read are the ones the file states | for every test model: counts by kind as expected, and every coordinate and parameter within one unit in the last place of the expected value |
> | 4 | Units | the same part in mm, inches and metres is the same part | the three models agree within rounding of the conversion |
> | 5 | Topology checks | a valid solid is recognized as valid and a broken one as broken | every valid model: closed, oriented, expected genus (0, 1 or 2). Every damaged model: the expected defect is reported |
> | 6 | Assemblies | parts land where the file puts them | the occurrence tree and every occurrence's transform as expected, for both assembly mechanisms |
> | 7 | Nothing skipped silently | every entity is either used, ignored by a stated rule, or reported | for every test file: instances in the file = used + ignored by design + reported. Each unsupported entity is reported with its id and its effect, and the rest of the file still loads |
> | 8 | Measured tolerance | the reader finds the real gap in a file | the displaced-vertex files report the constructed displacement within rounding |
> | 9 | Inspection tool | the report is right and stable | `fg inspect --json` equals the stored expected report for every test file |
> | 10 | Determinism | the same file always gives the same result | byte-identical reports across runs, thread counts, and the two compilers |
> | 11 | Build | clean on both compilers | MSVC and clang-cl build without warnings and pass every test |
> | 12 | Real files | it survives real exporter output | every file in `samples/` loads without crash or hang, criterion 7 holds for it, and its report is attached. **If no real file is available, the P1 report says so in its first line and P1 is reported as "passed on synthetic files only"** |
>
> Reported without a gate: reading time and peak memory for the largest file available.
>
> The P1 report will state every measured number and every seed, and list what could not be
> verified.

Open in VS Code: [docs/specs/P1.md:152](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:152)
<!-- context:end -->

## Connections
- [[P1 criterion 10 determinism across runs, thread counts and compilers]] - `references` [EXTRACTED]
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - `references` [EXTRACTED]
- [[P1 criterion 12 every real file under samples loads]] - `references` [EXTRACTED]
- [[P1 criterion 1 exchange-file parsing]] - `references` [EXTRACTED]
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - `references` [EXTRACTED]
- [[P1 criterion 3 geometry within one unit in the last place]] - `references` [EXTRACTED]
- [[P1 criterion 4 units (the mm, inch and metre models agree)]] - `references` [EXTRACTED]
- [[P1 criterion 5 topology checks (closed, oriented, genus; damaged models report their defect)]] - `references` [EXTRACTED]
- [[P1 criterion 6 assemblies (tree and transforms, both mechanisms)]] - `references` [EXTRACTED]
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - `references` [EXTRACTED]
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - `references` [EXTRACTED]
- [[P1 criterion 9 fg inspect --json equals the stored report]] - `references` [EXTRACTED]
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - `references` [EXTRACTED]
- [[P1 tests by module]] - `references` [EXTRACTED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Fixture_Shell_Emission