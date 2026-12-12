---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 423"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_423
---

# dfm_check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:176](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:176)

```cpp
bool dfm_check(std::string_view text, DfmCheck& out) {
  for (const DfmCheck c :
       {DfmCheck::Walls, DfmCheck::Corners, DfmCheck::Reach, DfmCheck::Clearance}) {
    if (text == to_string(c)) {
      out = c;
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[DfmCheck]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[string_view_31]] - `references` [EXTRACTED]
- [[to_string()_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_423