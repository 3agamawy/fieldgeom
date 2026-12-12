---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# Field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:37)

```cpp
// ------------------------------------------------------------------------------ asking the engine
// The evaluator with a memory: the surface is built in rounds, and most points of a round were
// asked in the one before.
class Field {
 public:
  Field(const eval::Evaluator& evaluator, JobContext& job) : evaluator_(evaluator), job_(job) {}
  // How far off a certified value may be. The bound says it, and it counts.
  void within(double mm) { within_ = mm; }
  double waited() const { return waited_; }  // for the field's answers, seconds
  // After each piece of a question: how many of its new points have their answers.
  std::function<void(std::size_t done, std::size_t of)> on_piece;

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

  // Moves every point onto the surface, as far as the field leads it there.
  void project(std::vector<Vec3>& points, int steps) {
    for (int step = 0; step < steps; ++step) {
      const std::vector<eval::Sample> s = ask(points, eval::Certify::None);
      for (std::size_t i = 0; i < points.size(); ++i) {
        if (std::isfinite(s[i].value)) points[i] = points[i] - s[i].value * s[i].gradient;
      }
    }
  }

  // For every point an upper bound of its distance to the true surface. Where the engine
  // certifies the distance it is that. Elsewhere the field is a lower bound only, so the point is
  // led towards the surface, and the way there is added. On an edge, and where two faces
  // coincide, no distance is certified at all. But a point that is certainly inside and one that
  // is certainly outside, both within `step_mm`, have the surface between them. Infinite: none of
  // this gave a bound.
```
*… 83 more lines: [src/mesh/surface.cpp:34-196](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:34)*
<!-- context:end -->

## Connections
- [[dot-Field()_1]] - `method` [EXTRACTED]
- [[dot-ask()]] - `method` [EXTRACTED]
- [[dot-project()]] - `method` [EXTRACTED]
- [[dot-spread()]] - `method` [EXTRACTED]
- [[dot-upper()]] - `method` [EXTRACTED]
- [[dot-waited()]] - `method` [EXTRACTED]
- [[dot-within()]] - `method` [EXTRACTED]
- [[Builder]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Hash]] - `contains` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Memory_3]] - `contains` [EXTRACTED]
- [[certified_]] - `defines` [EXTRACTED]
- [[function_4]] - `references` [EXTRACTED]
- [[kFirst]] - `defines` [EXTRACTED]
- [[kLeast]] - `defines` [EXTRACTED]
- [[kSmall]] - `defines` [EXTRACTED]
- [[on_piece]] - `defines` [EXTRACTED]
- [[piece_]] - `defines` [EXTRACTED]
- [[plain_]] - `defines` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179