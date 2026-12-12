---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 38"
location: "L1432"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_38
---

# listen_problem()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:1432](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1432)

```cpp
std::string listen_problem(const std::string& address) {
  if (address == "0.0.0.0" || address == "::" || address == "[::]") {
    return address +
           " would answer on every network of this computer: give the address the others "
           "type, such as 192.168.1.20";
  }
  if (address.find(':') != std::string::npos) {
    return "give an IPv4 address or the name of this computer, such as 192.168.1.20";
  }
  return "";
}
```
<!-- context:end -->

## Connections
- [[dot-start()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_38