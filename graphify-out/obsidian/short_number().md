---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# short_number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:28)

```cpp
std::string short_number(double v) {
  char buffer[40];
  const auto end =
      std::to_chars(buffer, buffer + sizeof buffer, v, std::chars_format::general, 3).ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[check()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint_lines()]] - `calls` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186