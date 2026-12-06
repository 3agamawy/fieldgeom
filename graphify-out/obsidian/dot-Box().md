---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L438"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# .Box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:438](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:438)

```cpp
  Box() {
    text = read_file("box_bspline.stp");
    const std::string key = "=B_SPLINE_CURVE_WITH_KNOTS('',1,(#";
    const std::size_t at = text.find(key);
    EXPECT_NE(at, std::string::npos);
    if (at == std::string::npos) return;
    const std::size_t hash = text.rfind('#', at);
    curve = std::stoull(text.substr(hash + 1, at - hash - 1));
    const std::size_t first = at + key.size();
    const std::size_t comma = text.find(",#", first);
    const std::size_t close = text.find(')', comma);
    a = text.substr(first, comma - first);
    b = text.substr(comma + 2, close - comma - 2);
  }
```
<!-- context:end -->

## Connections
- [[Box]] - `method` [EXTRACTED]
- [[read_file()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests