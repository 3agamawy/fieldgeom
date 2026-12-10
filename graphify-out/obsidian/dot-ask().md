---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:46)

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
    const Clock::time_point start = Clock::now();
    if (on_piece && !fresh.empty()) on_piece(0, fresh.size());
    // Pieces of about half a second, so that the bar moves and a cancel is heard, and never
    // larger than the evaluator's own. An answer does not depend on the piece it was asked in.
    for (std::size_t from = 0, n = 0; from < fresh.size() && !job_.cancelled(); from += n) {
      n = std::min(std::min(piece_, kPiece), fresh.size() - from);
      const Clock::time_point asked = Clock::now();
      evaluator_.eval(std::span<const Vec3>(fresh).subspan(from, n), options,
                      std::span<eval::Sample>(m.samples).subspan(base + from, n));
      const double took = since(asked);
      const double fits = took > 0.0 ? 0.5 * static_cast<double>(n) / took : 4.0 * n;
      piece_ = std::clamp<std::size_t>(static_cast<std::size_t>(std::min(fits, 4.0 * n)), 256,
                                       std::max<std::size_t>(kPiece, 256));
      if (on_piece) on_piece(from + n, fresh.size());
    }
    waited_ += since(start);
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
- [[Sample_16]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[on_piece]] - `calls` [EXTRACTED]
- [[since()_5]] - `calls` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]
- [[vector_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263