---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# read_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine_race.cpp]] · [bench/engine_race.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:51)

```cpp
std::vector<fg::Vec3> read_points(const std::string& path) {
  std::ifstream in(path, std::ios::binary | std::ios::ate);
  std::vector<fg::Vec3> out(in ? static_cast<std::size_t>(in.tellg()) / sizeof(fg::Vec3) : 0);
  in.seekg(0);
  in.read(reinterpret_cast<char*>(out.data()),
          static_cast<std::streamsize>(out.size() * sizeof(fg::Vec3)));
  return out;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[engine_race.cpp]] - `contains` [EXTRACTED]
- [[main()_4]] - `calls` [EXTRACTED]
- [[string_41]] - `references` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228