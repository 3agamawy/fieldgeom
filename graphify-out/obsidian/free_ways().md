---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L507"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# free_ways()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:507](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:507)

```cpp
// Is the straight way from starts[q] to ends[q] free of the body? The end lies on a surface, so
// the way may meet one within two hits of its end. A way that is not free sets blocked[which[q]].
void free_ways(const Body& body, std::span<const Vec3> starts, std::span<const Vec3> ends,
               double hit, std::span<const std::size_t> which, std::vector<char>& blocked,
               std::uint64_t& asked, JobContext& job) {
  std::vector<Line> lines(starts.size());
  for (std::size_t q = 0; q < starts.size(); ++q) {
    const Vec3 to = ends[q] - starts[q];
    lines[q] = {starts[q], unit(to), norm(to)};
  }
  std::vector<Stop> stops;
  follow(body, lines, hit, false, stops, asked, job);
  for (std::size_t q = 0; q < starts.size(); ++q) {
    const Stop& s = stops[q];
    if (s.unsure || (s.met && s.t < lines[q].t_max - 2.0 * hit)) blocked[which[q]] = 1;
  }
}
```
<!-- context:end -->

## Connections
- [[Body_2]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[reach()]] - `calls` [EXTRACTED]
- [[size_t_30]] - `references` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]
- [[uint64_t_26]] - `references` [EXTRACTED]
- [[unit()_4]] - `calls` [EXTRACTED]
- [[vector_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211