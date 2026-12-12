---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:40)

```cpp
bool number(std::string_view text, double& out) {
  const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), out);
  return error == std::errc{} && end == text.data() + text.size() && std::isfinite(out);
}
```
<!-- context:end -->

## Connections
- [[dfm()_1]] - `calls` [EXTRACTED]
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[mesh()]] - `calls` [EXTRACTED]
- [[string_view_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405