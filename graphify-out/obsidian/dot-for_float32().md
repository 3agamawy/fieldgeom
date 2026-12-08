---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L577"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .for_float32()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:577](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:577)

```cpp
  void for_float32() {
    const auto f32 = [](double v) { return static_cast<float>(v); };
    for (brick::FaceT<double>& f : t_.faces) {
      const double size = brick::norm(f.o) + f.r + f.big;
      f.err = error<double>(size);
      t_.faces32.push_back({low(f.o), low(f.z), low(f.lo), low(f.hi), f32(f.r), f32(f.big),
                            f32(f.c1), f32(f.s1), f32(f.tip), f32(f.sense), error<float>(size),
                            f.kind, f.name, f.first, f.count});
    }
    for (brick::CurveT<double>& k : t_.curves) {
      const double size = brick::norm(k.o) + k.radius + k.len;
      k.err = error<double>(size);
      t_.curves32.push_back({low(k.o), low(k.z), low(k.n0), low(k.v0), low(k.n1), low(k.v1),
                             low(k.lo), low(k.hi), f32(k.radius), f32(k.len), f32(k.fat),
                             f32(k.off), error<float>(size), k.kind, k.flags});
    }
    for (const brick::UseT<double>& u : t_.uses) {
      t_.uses32.push_back({low(u.n), u.curve, u.name, u.by, u.by_count});
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-error()_1]] - `calls` [EXTRACTED]
- [[dot-low()]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157