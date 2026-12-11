---
source_file: "tests/shape_v1_test.cpp"
type: "code"
community: "Community 217"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# shapes_in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_v1_test.cpp]] · [tests/shape_v1_test.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_v1_test.cpp:33)

```cpp
std::vector<fs::path> shapes_in(const fs::path& folder) {
  std::vector<fs::path> out;
  std::error_code none;
  for (const fs::directory_entry& e : fs::directory_iterator(folder, none)) {
    const std::string name = e.path().filename().string();
    const std::string end = ".shape.json";
    if (name.size() > end.size() && name.compare(name.size() - end.size(), end.size(), end) == 0) {
      out.push_back(e.path());
    }
  }
  std::sort(out.begin(), out.end());
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[path_4]] - `references` [EXTRACTED]
- [[shape_v1_test.cpp]] - `contains` [EXTRACTED]
- [[vector_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217