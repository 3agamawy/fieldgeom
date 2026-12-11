---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# Text

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:35)

```cpp
struct Text {
  char* at;
  int room;
  void say(std::string_view what) const {
    if (at == nullptr || room <= 0) return;
    const std::size_t n = std::min(what.size(), static_cast<std::size_t>(room) - 1);
    std::memcpy(at, what.data(), n);
    at[n] = 0;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-say()]] - `method` [EXTRACTED]
- [[at_30]] - `defines` [EXTRACTED]
- [[ended_well()]] - `references` [EXTRACTED]
- [[guarded()]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[room]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85