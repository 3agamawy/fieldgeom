---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L12"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# ExchangeFile::find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::find` · in [[part21.cpp]] · [src/step/part21.cpp:12](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:12)

```cpp
std::int64_t ExchangeFile::find(std::uint64_t id) const {
  const auto it = std::lower_bound(id_index.begin(), id_index.end(), id,
                                   [](const std::pair<std::uint64_t, std::uint32_t>& e,
                                      std::uint64_t v) { return e.first < v; });
  if (it == id_index.end() || it->first != id) return -1;
  return it->second;
}
```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[int64_t]] - `references` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names