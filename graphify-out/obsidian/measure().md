---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L450"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# measure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

[bench/freeform_trial.cpp:450](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:450)

```cpp
bool measure(const fg::brep::FaceSet& set, const fg::trial::Part& part,
             const std::vector<const PatchFace*>& faces,
             const std::vector<fg::trial::Query>& points, const Settings& settings,
             const char* where) {
  std::vector<fg::trial::Answer> card;
  double kernel = 0.0;
  double total = 0.0;
  std::string why;
  if (!fg::trial::search(part, points, card, kernel, total, why)) {
    std::printf("  the GPU failed: %s\n", why.c_str());
    return false;
  }
  const std::size_t n = std::min(points.size(), settings.check);
  std::vector<Foot> feet(n);
  const double search = timed(n, [&](std::size_t i) { feet[i] = nearest(faces, points[i]); });
  std::vector<double> whole_of(n);
  const double whole = timed(n, [&](std::size_t i) { whole_of[i] = set.eval(points[i].at).clear; });

  std::vector<std::size_t> back;
  std::size_t open = 0;
  double looks = 0.0;
  for (std::size_t i = 0; i < card.size(); ++i) {
    looks += card[i].looks;
    open += card[i].open;
    if (card[i].open != 0 && back.size() < n) {
      back.push_back(i);
    }
  }
  // The same few over and over when there are few, so that starting the threads does not count.
  std::vector<double> redone(back.empty() ? 0 : std::max<std::size_t>(back.size(), 2000));
  const double again = timed(redone.size(), [&](std::size_t i) {
    redone[i] = nearest(faces, points[back[i % back.size()]]).lo;
  });
  const double one = back.empty() ? 0.0 : again / static_cast<double>(redone.size());
  std::size_t apart = 0;
  std::size_t sides = 0;
  double worst = 0.0;
  double widest = 0.0;
  for (std::size_t i = 0; i < n; ++i) {
    const fg::trial::Answer& a = card[i];
    const Foot& f = feet[i];
    if (a.open != 0) {
      continue;
    }
    const double lo = a.lo;
    const double hi = a.hi;
    const double off = std::max(lo - f.hi, f.lo - hi);
    apart += off > 0.0 ? 1 : 0;
    worst = std::max(worst, off);
    widest = std::max(widest, hi - lo);
    sides += a.side * f.side < 0 ? 1 : 0;
  }
  const double per = 1.0 / static_cast<double>(n);
  const double all = static_cast<double>(points.size());
  const double gpu = total / all + one * static_cast<double>(open) / all;
  std::printf(
      "  %-6s GPU %.2f M/s (kernel %.2f), with those handed back %.3f M/s | 8 threads %.3f M/s, "
      "whole answer %.3f M/s | %.1fx\n",
      where, 1e-6 * all / total, 1e-6 * all / kernel, 1e-6 / gpu, 1e-6 / (search * per),
      1e-6 / (whole * per), search * per / gpu);
  std::printf(
      "         apart %zu (%.1e), sides %zu, widest %.1e, handed back %.3f%%, %.1f "
      "looks\n",
      apart, worst, sides, widest, 100.0 * static_cast<double>(open) / all, looks / all);
  std::fflush(stdout);
  return apart == 0;
}
```
<!-- context:end -->

## Connections
- [[FaceSet_12]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Part_9]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Query]] - `references` [EXTRACTED]
- [[Settings_1]] - `references` [EXTRACTED]
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `contains` [EXTRACTED]
- [[nearest()_2]] - `calls` [EXTRACTED]
- [[run()_8]] - `calls` [EXTRACTED]
- [[timed()_1]] - `calls` [EXTRACTED]
- [[vector_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210