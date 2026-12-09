---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# Field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:28)

```cpp
// ------------------------------------------------------------------------------ asking the engine
// The evaluator with a memory: the surface is built in rounds, and most points of a round were
// asked in the one before.
class Field {
 public:
  Field(const eval::Evaluator& evaluator, JobContext& job) : evaluator_(evaluator), job_(job) {}
  // How far off a certified value may be. The bound says it, and it counts.
  void within(double mm) { within_ = mm; }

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
  std::vector<double> upper(std::span<const Vec3> points, double step_mm) {
    std::vector<double> out(points.size(), kInf);
    std::vector<Vec3> at(points.begin(), points.end());
    std::vector<std::size_t> open(points.size());
    for (std::size_t i = 0; i < open.size(); ++i) open[i] = i;
    for (int step = 0; step < 4 && !open.empty(); ++step) {
      std::vector<Vec3> now;
      for (const std::size_t i : open) now.push_back(at[i]);
      const std::vector<eval::Sample> s = ask(now, eval::Certify::Witness);
      std::vector<std::size_t> left;
      for (std::size_t k = 0; k < open.size(); ++k) {
        const std::size_t i = open[k];
        if (s[k].status == eval::Status::Certified) {
          out[i] = norm(at[i] - points[i]) + std::abs(s[k].value) + s[k].error_bound;
        } else if (std::isfinite(s[k].value)) {
          at[i] = at[i] - s[k].value * s[k].gradient;
          left.push_back(i);
        }
      }
      open = std::move(left);
    }
    // Eight directions that no plane of a usual part holds.
    const double len = std::sqrt(0.53 * 0.53 + 0.57 * 0.57 + 0.63 * 0.63) * (1.0 + 1e-12);
    const double a = 0.53 * step_mm / len;
    const double b = 0.57 * step_mm / len;
    const double c = 0.63 * step_mm / len;
    std::vector<Vec3> around;
    for (const std::size_t i : open) {
```
*… 41 more lines: [src/mesh/surface.cpp:25-145](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:25)*
<!-- context:end -->

## Connections
- [[dot-Field()]] - `method` [EXTRACTED]
- [[dot-ask()]] - `method` [EXTRACTED]
- [[dot-project()]] - `method` [EXTRACTED]
- [[dot-upper()]] - `method` [EXTRACTED]
- [[dot-within()]] - `method` [EXTRACTED]
- [[Builder_1]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Hash]] - `contains` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Memory_3]] - `contains` [EXTRACTED]
- [[certified_]] - `defines` [EXTRACTED]
- [[plain_]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263