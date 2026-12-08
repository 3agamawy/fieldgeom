---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:34)

```cpp
  // One sample per point. After a cancel the samples are empty ones.
  std::vector<eval::Sample> ask(std::span<const Vec3> points, eval::Certify certify) {
    Memory& m = certify == eval::Certify::None ? plain_ : certified_;
    std::vector<std::uint32_t> at(points.size());
    std::vector<Vec3> fresh;
    for (std::size_t i = 0; i < points.size(); ++i) {
      const std::uint32_t next = static_cast<std::uint32_t>(m.samples.size() + fresh.size());
      const auto [it, added] = m.index.try_emplace(points[i], next);
      if (added) fresh.push_back(points[i]);
      at[i] = it->second;
    }
    const std::size_t base = m.samples.size();
    m.samples.resize(base + fresh.size());
    eval::EvalOptions options;
    options.certify = certify;
    options.within_mm = within_;
    const std::size_t kPiece = evaluator_.batch();
    for (std::size_t from = 0; from < fresh.size() && !job_.cancelled(); from += kPiece) {
      const std::size_t n = std::min(kPiece, fresh.size() - from);
      evaluator_.eval(std::span<const Vec3>(fresh).subspan(from, n), options,
                      std::span<eval::Sample>(m.samples).subspan(base + from, n));
    }
    std::vector<eval::Sample> out(points.size());
    for (std::size_t i = 0; i < points.size(); ++i) out[i] = m.samples[at[i]];
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-project()]] - `calls` [EXTRACTED]
- [[dot-upper()]] - `calls` [EXTRACTED]
- [[Certify]] - `references` [EXTRACTED]
- [[Field]] - `method` [EXTRACTED]
- [[Sample_13]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[span_15]] - `references` [EXTRACTED]
- [[vector_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263