---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# Refused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:46)

```cpp
// A request that cannot be done, and the status that says so.
struct Refused : std::runtime_error {
  Refused(int status_, const std::string& why) : std::runtime_error(why), status(status_) {}
  int status;
};
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `method` [EXTRACTED]
- [[runtime_error]] - `inherits` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[status_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171