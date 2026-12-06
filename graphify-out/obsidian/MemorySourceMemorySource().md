---
source_file: "src/io/source.cpp"
type: "code"
community: "Assembly Reader"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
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
- [[string_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader