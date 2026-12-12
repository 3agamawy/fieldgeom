---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:55)

```cpp
void follow(const Body& body, std::span<const Line> lines, double hit, bool inside,
            std::vector<Stop>& out, std::uint64_t& asked, JobContext& job) {
  out.assign(lines.size(), Stop{});
  std::vector<std::uint32_t> active(lines.size());
  for (std::uint32_t i = 0; i < lines.size(); ++i) active[i] = i;
  std::vector<Vec3> points;
  std::vector<eval::Sample> samples;
  std::vector<std::uint32_t> next;
  for (int round = 0; round < 20000 && !active.empty(); ++round) {
    if (job.cancelled()) break;
    points.resize(active.size());
    for (std::size_t q = 0; q < active.size(); ++q) {
      const Line& l = lines[active[q]];
      points[q] = l.origin + out[active[q]].t * l.way;
    }
    ask(*body.evaluator, points, false, samples, asked);
    next.clear();
    for (std::size_t q = 0; q < active.size(); ++q) {
      const std::uint32_t i = active[q];
      Stop& s = out[i];
      s.sample = samples[q];
      if (samples[q].status == eval::Status::Unknown || !std::isfinite(samples[q].value)) {
        s.met = true;
        s.unsure = true;
        continue;
      }
      const double free = (inside ? -samples[q].value : samples[q].value);
      if (round == 0) s.first = free;
      if (free <= hit) {
        s.met = true;
        continue;
      }
      s.t += std::max(free - samples[q].error_bound, 0.5 * hit);
      if (s.t >= lines[i].t_max) {
        s.t = lines[i].t_max;
        continue;  // ran out: nothing met
      }
      next.push_back(i);
    }
    active.swap(next);
  }
  for (const std::uint32_t i : active) {
    out[i].met = true;
    out[i].unsure = true;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[Body_3]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Line_1]] - `references` [EXTRACTED]
- [[Stop]] - `references` [EXTRACTED]
- [[ask()_1]] - `calls` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[free_ways()]] - `calls` [EXTRACTED]
- [[reach()]] - `calls` [EXTRACTED]
- [[span_18]] - `references` [EXTRACTED]
- [[thin_walls()]] - `calls` [EXTRACTED]
- [[uint64_t_27]] - `references` [EXTRACTED]
- [[vector_61]] - `references` [EXTRACTED]
- [[wall_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211