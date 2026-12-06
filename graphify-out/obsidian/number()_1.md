---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 123"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:25)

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
- [[probe()]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[read_points()]] - `calls` [EXTRACTED]
- [[string_view_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123