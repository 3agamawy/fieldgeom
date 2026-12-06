---
source_file: "tests/reader_fuzz_test.cpp"
type: "code"
community: "Expected Edge Data"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_fuzz_test.cpp]] · [tests/reader_fuzz_test.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_fuzz_test.cpp:72)

graphify keeps one node for all the test cases of a file. They are:

- [`ReaderFuzz.TenThousandCorruptedCopiesNeitherCrashNorHang`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_fuzz_test.cpp:72)
<!-- context:end -->

## Connections
- [[dot-has_errors()]] - `calls` [INFERRED]
- [[ReaderFuzz]] - `references` [EXTRACTED]
- [[TenThousandCorruptedCopiesNeitherCrashNorHang]] - `references` [EXTRACTED]
- [[corrupt()]] - `calls` [EXTRACTED]
- [[read_file()]] - `calls` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data