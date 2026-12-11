---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# lines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:60)

```cpp
// One name a line.
std::vector<std::string> lines(const char* text) {
  std::vector<std::string> out;
  std::string_view rest = text != nullptr ? text : "";
  while (!rest.empty()) {
    const std::size_t end = std::min(rest.find('\n'), rest.size());
    out.emplace_back(rest.substr(0, end));
    rest.remove_prefix(std::min(end + 1, rest.size()));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[fg_changed()]] - `calls` [EXTRACTED]
- [[fg_simulate()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[string_108]] - `references` [EXTRACTED]
- [[vector_119]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85