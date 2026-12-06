---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::Reader()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Reader` · in [[reader.cpp]] · [src/step/reader.cpp:109](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:109)

```cpp
Reader::Reader(const ExchangeFile& file, io::ImportResult& out, JobContext& job)
    : file_(file),
```
<!-- context:end -->

## Connections
- [[dot-ent()]] - `calls` [INFERRED]
- [[dot-info()_3]] - `calls` [EXTRACTED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records