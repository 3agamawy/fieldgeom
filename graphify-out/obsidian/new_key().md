---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# new_key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:57)

```cpp
std::string new_key() {
  std::random_device device;
  std::uniform_int_distribution<int> digit(0, 15);
  std::string key;
  for (int i = 0; i < 64; ++i) key += "0123456789abcdef"[digit(device)];
  return key;
}
```
<!-- context:end -->

## Connections
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122