---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 211"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_work.cpp]] · [bench/face_work.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:42)

```cpp
  void eval(std::span<const fg::Vec3> p, const fg::eval::EvalOptions& options,
            std::span<fg::eval::Sample> out) const override {
    const Clock::time_point start = Clock::now();
    within.eval(p, options, out);
    seconds += since(start);
    last = options;
    points.insert(points.end(), p.begin(), p.end());
    for (const fg::eval::Sample& s : out) patches.push_back(s.patch);
  }
```
<!-- context:end -->

## Connections
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Sample_15]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Watch]] - `method` [EXTRACTED]
- [[main()_12]] - `calls` [EXTRACTED]
- [[since()_6]] - `calls` [EXTRACTED]
- [[span_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211