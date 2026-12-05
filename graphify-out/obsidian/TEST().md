---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[real_files_test.cpp]] · [tests/real_files_test.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:42)

graphify keeps one node for all the test cases of a file. They are:

- [`RealFiles.ExchangeFileLayer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:42)
- [`RealFiles.WholeImport`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:81): P1 criterion 12: every file is read to the end through the engine, as a client reads it, without a crash or a hang, and every instance in it is accounted for (criterion 7). What the reader made of each file is printed: the P1 report quotes these lines.
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [INFERRED]
- [[ExchangeFileLayer]] - `references` [EXTRACTED]
- [[RealFiles]] - `references` [EXTRACTED]
- [[WholeImport]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `contains` [EXTRACTED]
- [[sample_files()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests