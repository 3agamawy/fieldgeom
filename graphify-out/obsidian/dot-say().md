---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# .say()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:39)

```cpp
  void say(std::string_view what) const {
    if (at == nullptr || room <= 0) return;
    const std::size_t n = std::min(what.size(), static_cast<std::size_t>(room) - 1);
    std::memcpy(at, what.data(), n);
    at[n] = 0;
  }
```
<!-- context:end -->

## Connections
- [[Text]] - `method` [EXTRACTED]
- [[string_view_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85