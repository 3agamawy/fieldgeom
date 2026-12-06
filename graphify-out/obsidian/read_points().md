---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Expected Shell Data"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# read_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:48)

```cpp
// One point per line. False, with `why`, at the first line that is not one.
bool read_points(const std::string& path, std::vector<Vec3>& out, std::string& why) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    why = "cannot open \"" + path + "\"";
    return false;
  }
  std::string line;
  for (std::size_t n = 1; std::getline(in, line); ++n) {
    double v[3] = {};
    int found = 0;
    bool bad = false;
    std::size_t at = 0;
    const auto is_gap = [](char c) {
      return c == ' ' || c == '\t' || c == ',' || c == ';' || c == '\r';
    };
    while (at < line.size() && !bad) {
      if (is_gap(line[at])) {
        ++at;
        continue;
      }
      if (found == 0 && line[at] == '#') break;
      std::size_t end = at;
      while (end < line.size() && !is_gap(line[end])) ++end;
      bad = found == 3 || !number(std::string_view(line).substr(at, end - at), v[found]);
      ++found;
      at = end;
    }
    if (found == 0 && !bad) continue;
    if (bad || found != 3) {
      why = "\"" + path + "\", line " + std::to_string(n) +
            ": expected three numbers, a point in millimetres";
      return false;
    }
    out.push_back({v[0], v[1], v[2]});
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[number()_3]] - `calls` [EXTRACTED]
- [[probe()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_47]] - `references` [EXTRACTED]
- [[vector_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data