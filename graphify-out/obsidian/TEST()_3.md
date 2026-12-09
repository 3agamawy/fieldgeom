---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Community 156"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_156
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[real_files_test.cpp]] · [tests/real_files_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:73)

graphify keeps one node for all the test cases of a file. They are:

- [`RealFiles.ExchangeFileLayer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:73)
- [`RealFiles.WholeImport`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:112): P1 criterion 12: every file is read to the end through the engine, as a client reads it, without a crash or a hang, and every instance in it is accounted for (criterion 7). What the reader made of each file is printed: the P1 report quotes these lines.
- [`RealFiles.TheSignAgreesWithRaysAndTheStatusesAreMeasured`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:208): P2 criterion 22: on real exporter output the sign found from the nearest face, edge or vertex agrees with the sign found by counting crossings along rays, which uses no face normal. The shares of certified, bound-only and unknown results are measured over each model's field.  One line is printed per folder under samples/, never per file: the folder of the user's own files is private (docs/DECISIONS.md, U16), and a line of totals says nothing about a part.
<!-- context:end -->

## Connections
- [[dot-contains()_2]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[ExchangeFileLayer]] - `references` [EXTRACTED]
- [[RealFiles]] - `references` [EXTRACTED]
- [[TheSignAgreesWithRaysAndTheStatusesAreMeasured]] - `references` [EXTRACTED]
- [[WholeImport]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `contains` [EXTRACTED]
- [[sample_files()]] - `calls` [EXTRACTED]
- [[top_folder()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_156