---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Expected Shell Data"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:27)

```cpp
// A finite number that is the whole of `text`.
bool number(std::string_view text, double& out) {
  if (!text.empty() && text.front() == '+') text.remove_prefix(1);
  if (text.empty()) return false;
  const auto r = std::from_chars(text.data(), text.data() + text.size(), out);
  return r.ec == std::errc() && r.ptr == text.data() + text.size() && std::isfinite(out);
}
```
<!-- context:end -->

## Connections
- [[probe()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[read_points()]] - `calls` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data