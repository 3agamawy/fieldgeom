---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L203"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# size_error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:203](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:203)

```cpp
// "" when x is a size: finite and above zero (or zero too, when that is allowed).
std::string size_error(std::string_view shape, std::string_view what, double x, bool zero_ok) {
  if (std::isfinite(x) && (x > 0.0 || (zero_ok && x == 0.0))) {
    return {};
  }
  return std::string(shape) + ": the " + std::string(what) + " must be " +
         (zero_ok ? "0 or more" : "greater than 0") + ", but it is " + number(x);
}
```
<!-- context:end -->

## Connections
- [[check()]] - `calls` [EXTRACTED]
- [[number()_1]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[string_27]] - `references` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders