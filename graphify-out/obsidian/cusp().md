---
source_file: "bench/main.cpp"
type: "code"
community: "Community 22"
location: "L84"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_22
---

# cusp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[benchmain.cpp]] · [bench/main.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/bench/main.cpp:84)

```cpp
// The cusp of C1 (docs/specs/C1.md): a cube of 20 mm, a ball end of radius 2 mm, 41 passes
// 0.1 mm apart with the tip at z = 19. The certified height of the ridge between two passes,
// against the closed form R - sqrt(R^2 - (s/2)^2). The search is timed apart from the making of
// the stock.
void cusp(fg::bench::Context& ctx) {
  using Clock = std::chrono::steady_clock;
  fg::graph::Graph g;
  const fg::graph::NodeId box = g.add(fg::graph::Kind::Box, {}, {20.0, 20.0, 20.0});
  const fg::graph::NodeId root = g.add(fg::graph::Kind::Transform, {box}, {10.0, 10.0, 10.0});
  fg::process::Stock stock(g, root);
  std::vector<fg::sweep::Move> moves;
  for (int j = 0; j <= 40; ++j) {
    const double y = 8.0 + 0.1 * j;
    moves.push_back({{-4.0, y, 19.0}, {24.0, y, 19.0}});
  }
  std::string why;
  if (!stock.cut(fg::sweep::ball_end(2.0, 10.0), moves, &why)) {
    throw std::runtime_error("the cut was refused: " + why);
  }
  const fg::compile::Compiled compiled = stock.program();
  if (compiled.program == nullptr) throw std::runtime_error("the stock has no field");

  const fg::Box3 window{{5.0, 9.0, 18.5}, {15.0, 11.0, 20.5}};
  const Clock::time_point start = Clock::now();
  const fg::query::Highest h = fg::query::highest_point(*compiled.program, window, 1e-9);
  const double search = std::chrono::duration<double>(Clock::now() - start).count();
  if (!h.found || !h.complete) throw std::runtime_error("the height search did not finish");

  const double closed_form = 0.000625097686779504;  // mm
  ctx.metric("search", search * 1e3, "ms");
  ctx.metric("boxes", static_cast<double>(h.boxes), "count");
  ctx.metric("height_lo", (h.z.lo() - 19.0) * 1e6, "nm");
  ctx.metric("height_hi", (h.z.hi() - 19.0) * 1e6, "nm");
  ctx.metric("closed_form", closed_form * 1e6, "nm");
  ctx.accuracy(std::fabs(h.z.mid() - 19.0 - closed_form), h.z.rad());
}
```
<!-- context:end -->

## Connections
- [[dot-accuracy()]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-metric()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[Context_3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [INFERRED]
- [[benchmain.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_22