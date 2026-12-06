---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L212"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .rollback()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:212](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:212)

```cpp
  void rollback(std::size_t records, std::size_t values, std::size_t text) {
    file_.records.resize(records);
    file_.values.resize(values);
    file_.text.resize(text);
    stack_.clear();
  }
```
<!-- context:end -->

## Connections
- [[dot-parse_data_section()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[size_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names