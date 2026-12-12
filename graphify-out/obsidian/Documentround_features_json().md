---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L273"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::round_features_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::round_features_json` · in [[document.cpp]] · [src/api/document.cpp:273](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:273)

```cpp
std::string Document::round_features_json() const {
  JsonWriter w;
  write_round_features(w);
  return w.take();
}
```
<!-- context:end -->

## Connections
- [[dot-write_round_features()]] - `calls` [EXTRACTED]
- [[Document]] - `method` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378