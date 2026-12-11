---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# real()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:54)

```cpp
// A STEP real that reads back as the same float64.
std::string real(double v) {
  char text[40];
  std::snprintf(text, sizeof text, "%.17g", v);
  std::string s = text;
  if (s.find_first_of(".e") == std::string::npos) s += '.';
  return s;
}
```
<!-- context:end -->

## Connections
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]
- [[written_there()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67