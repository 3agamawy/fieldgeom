---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 305"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_305
---

# cookie()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:73)

```cpp
// The value of one cookie of a Cookie header.
std::string_view cookie(std::string_view header, std::string_view name) {
  while (!header.empty()) {
    const std::size_t end = std::min(header.find(';'), header.size());
    std::string_view one = header.substr(0, end);
    while (!one.empty() && one.front() == ' ') one.remove_prefix(1);
    if (one.size() > name.size() && one.substr(0, name.size()) == name && one[name.size()] == '=') {
      return one.substr(name.size() + 1);
    }
    header.remove_prefix(std::min(end + 1, header.size()));
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[dot-guard()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_view_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_305