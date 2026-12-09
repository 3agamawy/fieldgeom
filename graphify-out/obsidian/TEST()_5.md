---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Community 156"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_156
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[real_files_test.cpp]] · [tests/real_files_test.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:75)

graphify keeps one node for all the test cases of a file. They are:

- [`RealFiles.ExchangeFileLayer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:75)
- [`RealFiles.WholeImport`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:114): P1 criterion 12: every file is read to the end through the engine, as a client reads it, without a crash or a hang, and every instance in it is accounted for (criterion 7). What the reader made of each file is printed: the P1 report quotes these lines.
- [`RealFiles.TheSignAgreesWithRaysAndTheStatusesAreMeasured`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:210): P2 criterion 22: on real exporter output the sign found from the nearest face, edge or vertex agrees with the sign found by counting crossings along rays, which uses no face normal. The shares of certified, bound-only and unknown results are measured over each model's field.  One line is printed per folder under samples/, never per file: the folder of the user's own files is private (docs/DECISIONS.md, U16), and a line of totals says nothing about a part.
- [`RealFiles.ABoundForEachPlaceHoldsOnPublicParts`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:391): plans/VIEWER_FIXES.md, item 5, mark E3 on public files: on the files of samples/benchcad (100 of them in the quick tier), every exact solid of planes, cylinders and cones, which a brute-force search can sample without a twin, is asked by the reference and by the bricks (the bits the card gives). With the gaps that can matter at each point no answer may miss the brute-force distance where it does not miss it with the gaps of the whole solid too: those misses come from the samples, and are counted apart. One line of totals is printed, never a line per file.
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[ABoundForEachPlaceHoldsOnPublicParts]] - `references` [EXTRACTED]
- [[ExchangeFileLayer]] - `references` [EXTRACTED]
- [[RealFiles]] - `references` [EXTRACTED]
- [[TheSignAgreesWithRaysAndTheStatusesAreMeasured]] - `references` [EXTRACTED]
- [[WholeImport]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `contains` [EXTRACTED]
- [[sample_files()]] - `calls` [EXTRACTED]
- [[top_folder()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_156