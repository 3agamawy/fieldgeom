---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 13"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_13
---

# .add_occurrence()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::add_occurrence` · in [[reader_impl.h]] · [src/step/reader_impl.h:195](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:195)

```cpp
  void add_occurrence(std::uint32_t parent, std::uint32_t child, const Transform& t,
                      std::string name, Inst source);
```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_13