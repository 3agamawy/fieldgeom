---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:39)

```cpp
std::string number(double v, double per_unit) {
  v = std::round(v * per_unit) / per_unit;
  char buffer[400];
  const auto end =
      std::to_chars(buffer, buffer + sizeof buffer, v == 0.0 ? 0.0 : v, std::chars_format::fixed)
          .ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[string_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243