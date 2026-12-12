---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 28"
location: "L389"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# balls()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.cpp]] · [src/api/simulator.cpp:389](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:389)

```cpp
ToolBalls balls(const BallNoseTool& tool) {
  ToolBalls out;
  const double r = tool.radius;
  const double big = tool.holder_radius;
  if (!(r > 0.0) || !(tool.length >= r) || !(tool.miss > 0.0) || !(tool.holder_miss > 0.0) ||
      !(r + tool.length + std::abs(big) + std::abs(tool.holder_length) < 1e6)) {
    return out;
  }
  // The first ball is the nose.
  out.miss = fill(r, r, tool.length, std::min(tool.miss, 0.5 * r), false, out.balls);
  out.holder = static_cast<std::uint32_t>(out.balls.size());
  if (!(big >= r && tool.holder_length >= r)) return out;
  double most = fill(big, tool.length, tool.length + tool.holder_length,
                     std::min(tool.holder_miss, 0.5 * big), true, out.balls);

  // The foot and the rim are looked at all over. Between the looks it is no more than the way
  // there.
  constexpr int kTurns = 360;
  constexpr int kSteps = 60;
  const double up = std::min(big, tool.holder_length) / kSteps;
  const double in = (big - r) / kSteps;
  const double between = 0.5 * hypot2(2.0 * std::numbers::pi / kTurns * big, std::max(up, in));
  const auto look = [&](double x, double y, double z) {
    double least = 1e30;
    for (std::size_t i = out.holder; i < out.balls.size(); ++i) {
      const brick::Ball& b = out.balls[i];
      least = std::min(least, norm(Vec3{x - b.x, y - b.y, z - b.z}) - b.radius);
    }
    most = std::max(most, least + between);
  };
  for (int t = 0; t < kTurns; ++t) {
    const double c = std::cos(2.0 * std::numbers::pi * t / kTurns);
    const double s = std::sin(2.0 * std::numbers::pi * t / kTurns);
    for (int i = 0; i <= kSteps; ++i) {
      look(big * c, big * s, tool.length + i * up);
      look((r + i * in) * c, (r + i * in) * s, tool.length);
    }
  }
  out.larger = std::max(0.0, most - out.miss);
  for (std::size_t i = out.holder; i < out.balls.size(); ++i) {
    out.balls[i].radius += static_cast<float>(out.larger + 1e-6 * big);
  }
  out.larger += 2e-6 * big;
  return out;
}
```
<!-- context:end -->

## Connections
- [[BallNoseTool]] - `references` [EXTRACTED]
- [[ToolBalls]] - `references` [EXTRACTED]
- [[fill()]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[simulator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28