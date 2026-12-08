---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L180"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_tool()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:180](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:180)

```cpp
// Four numbers for each ball. Returns how many there are. `about`: the first ball of the holder,
// `miss` and `larger`, as in fg::api::ToolBalls.
FG_OUT int fg_tool(const double* sizes, float* out, int room_for, double* about) {
  return guarded<int>({nullptr, 0}, -1, [&] {
    const api::BallNoseTool tool{sizes[0], sizes[1], sizes[2], sizes[3], sizes[4], sizes[5]};
    const api::ToolBalls made = api::balls(tool);
    const std::vector<brick::Ball>& all = made.balls;
    about[0] = made.holder;
    about[1] = made.miss;
    about[2] = made.larger;
    if (static_cast<int>(all.size()) <= room_for) {
      std::memcpy(out, all.data(), all.size() * sizeof(brick::Ball));
    }
    return static_cast<int>(all.size());
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85