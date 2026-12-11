---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L304"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# prepare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:304](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:304)

```cpp
bool prepare(const std::string& file, std::size_t runs, unsigned threads, Case& c,
             std::string& why) {
  const std::size_t from = file.find_last_of("/\\") + 1;
  c.name = file.substr(from, file.find(".shape", from) - from);
  std::ifstream in(file, std::ios::binary);
  const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  fg::Diagnostics diagnostics;
  why = "not a design";
  if (!fg::graph::from_json(text, c.shape, diagnostics)) {
    return false;
  }
  const auto program = fg::compile::compile(c.shape.graph, c.shape.root).program;
  if (program == nullptr || !fg::compile::make_formula(*program, c.formula, why)) {
    return false;
  }
  fg::compile::make_edges(*program, c.formula);
  c.table = fg::boundary::build(*program);
  if (c.table.solid == nullptr) {
    why = c.table.why;
    return false;
  }
  const auto bricks = fg::brep::build_bricks(c.table.solid, fg::brep::motion_options());
  if (bricks == nullptr) {
    why = "no bricks";
    return false;
  }
  c.poses = passes(*bricks, runs / 2, false, threads);
  std::vector<brick::Pose> rest = passes(*bricks, runs - runs / 2, true, threads);
  for (brick::Pose& p : rest) {
    p.run += static_cast<std::uint32_t>(runs / 2);
  }
  c.poses.insert(c.poses.end(), rest.begin(), rest.end());
  return true;
}
```
<!-- context:end -->

## Connections
- [[Case_2]] - `references` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[passes()]] - `calls` [EXTRACTED]
- [[size_t_52]] - `references` [EXTRACTED]
- [[string_105]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69