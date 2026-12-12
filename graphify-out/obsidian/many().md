---
source_file: "src/io/report.cpp"
type: "code"
community: "Community 50"
location: "L344"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_50
---

# many()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:344](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:344)

```cpp
std::string many(std::uint64_t n, const char* one, const char* more) {
  return std::to_string(n) + " " + (n == 1 ? one : more);
}
```
<!-- context:end -->

## Connections
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[string_126]] - `references` [EXTRACTED]
- [[uint64_t_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_50