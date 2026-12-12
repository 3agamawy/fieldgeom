---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:47)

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
    // Points that take long lie together, as near a freeform face. So where the processor answers
    // (it has small pieces) a piece takes points from all over the question, and the first one of
    // a question is small: how long it took says how many points the next one may have. With the
    // GPU the order stays: spread out, drawings of public parts took up to 13% longer.
    const bool one_by_one = kPiece <= kSmall;
    const std::size_t stride = one_by_one ? spread(fresh.size()) : 1;
    std::vector<Vec3> some;
    std::vector<eval::Sample> answers;
    piece_ = one_by_one ? std::min(piece_, kFirst) : piece_;
    for (std::size_t from = 0, n = 0; from < fresh.size() && !job_.cancelled(); from += n) {
      n = std::min(std::min(piece_, kPiece), fresh.size() - from);
      some.resize(n);
      answers.assign(n, {});
      for (std::size_t k = 0; k < n; ++k) some[k] = fresh[(from + k) * stride % fresh.size()];
      const Clock::time_point asked = Clock::now();
      evaluator_.eval(some, options, answers);
      const double took = since(asked);
      for (std::size_t k = 0; k < n; ++k) {
        m.samples[base + (from + k) * stride % fresh.size()] = answers[k];
      }
      const double fits = took > 0.0 ? 0.5 * static_cast<double>(n) / took : 4.0 * n;
      piece_ = std::clamp<std::size_t>(static_cast<std::size_t>(std::min(fits, 4.0 * n)), kLeast,
                                       std::max(kPiece, kLeast));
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
- [[dot-spread()]] - `calls` [EXTRACTED]
- [[dot-upper()]] - `calls` [EXTRACTED]
- [[Certify]] - `references` [EXTRACTED]
- [[Field]] - `method` [EXTRACTED]
- [[Sample_23]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[on_piece]] - `calls` [EXTRACTED]
- [[since()_4]] - `calls` [EXTRACTED]
- [[span_25]] - `references` [EXTRACTED]
- [[vector_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263