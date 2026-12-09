---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 150"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# new_key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:51)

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
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150