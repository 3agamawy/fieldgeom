---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# read_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:62)

```cpp
bool read_text(std::string_view bytes, TriangleMesh& out, std::string& why) {
  Corners corners(out);
  Vec3 p[3];
  int have = 0;
  std::size_t at = 0;
  const auto word = [&]() {
    while (at < bytes.size() && static_cast<unsigned char>(bytes[at]) <= ' ') ++at;
    const std::size_t from = at;
    while (at < bytes.size() && static_cast<unsigned char>(bytes[at]) > ' ') ++at;
    return bytes.substr(from, at - from);
  };
  bool ended = false;
  for (std::string_view w = word(); !w.empty(); w = word()) {
    if (w == "endsolid") ended = true;
    if (w == "facet") have = 0;
    if (w != "vertex") continue;
    double v[3] = {};
    for (double& x : v) {
      std::string_view n = word();
      if (!n.empty() && n[0] == '+') n.remove_prefix(1);
      const auto [end, error] = std::from_chars(n.data(), n.data() + n.size(), x);
      if (error != std::errc() || end != n.data() + n.size() || !std::isfinite(x)) {
        why = "a corner is not three numbers";
        return false;
      }
    }
    if (have == 3) {
      why = "a facet has more than three corners";
      return false;
    }
    p[have++] = {v[0], v[1], v[2]};
    if (have == 3) triangle(out, corners, p);
  }
  if (!ended) why = "the file is cut short";
  return ended;
}
```
<!-- context:end -->

## Connections
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[read_stl()]] - `calls` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[string_view_3]] - `references` [EXTRACTED]
- [[triangle()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104