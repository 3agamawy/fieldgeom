---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L276"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .sizes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:276](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:276)

```cpp
  // Reads a primitive's numbers and turns them into the kernel's: radii and half sizes.
  bool sizes(const Node& n, prim::Params& k) {
    double v[4] = {0.0, 0.0, 0.0, 0.0};
    for (std::size_t i = 0; i < n.args.size(); ++i) {
      v[i] = g_.value(n.args[i]);
    }
    if (n.kind == Kind::Plane) {
      k = {v[0], v[1], v[2], v[3]};
    } else {
      const std::span<const Size> names = sizes_of(n.kind);
      for (std::size_t i = 0; i < names.size(); ++i) {
        if (!(v[i] > 0.0 || (names[i].zero_ok && v[i] == 0.0))) {
          error(n, "compile.size",
                describe(n) + ": the " + std::string(names[i].name) + " must be " +
                    (names[i].zero_ok ? "0 or more" : "greater than 0") + ", but it is " +
                    number(v[i]),
                "The shape cannot be built.");
          return false;
        }
        k[i] = 0.5 * v[i];
      }
      if (n.kind == Kind::Cone && v[0] == 0.0 && v[1] == 0.0) {
        error(n, "compile.size", describe(n) + ": the two diameters must not both be 0",
              "The shape cannot be built.");
        return false;
      }
      if (n.kind == Kind::Torus && !(v[1] < v[0])) {
        error(n, "compile.size",
              describe(n) +
                  ": the tube diameter must be smaller than the ring diameter, but "
                  "they are " +
                  number(v[1]) + " and " + number(v[0]),
              "The shape cannot be built.");
        return false;
      }
    }
    const std::string kernel = prim::check(static_cast<prim::Shape>(n.kind), k);
    if (!kernel.empty()) {
      error(n, "compile.size", describe(n) + ": " + kernel, "The shape cannot be built.");
      return false;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-error()]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[describe()_2]] - `calls` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[sizes_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers