---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# status_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:23)

```cpp
const char* status_name(eval::Status s) {
  switch (s) {
    case eval::Status::Certified:
      return "certified";
    case eval::Status::BoundOnly:
      return "bound_only";
    case eval::Status::Unknown:
      return "unknown";
  }
  return "unknown";
}
```
<!-- context:end -->

## Connections
- [[Status_15]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[write_json()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390