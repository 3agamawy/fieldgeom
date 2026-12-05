---
source_file: "src/io/source.cpp"
type: "code"
community: "Library Sources and Version"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# MemorySource::MemorySource()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::MemorySource::MemorySource` · in [[source.cpp]] · [src/io/source.cpp:10](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp:10)

```cpp
MemorySource::MemorySource(std::string name, std::string bytes)
    : name_(std::move(name)), bytes_(std::move(bytes)) {}
```
<!-- context:end -->

## Connections
- [[source.cpp]] - `contains` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version