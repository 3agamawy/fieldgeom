---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 212"
location: "L661"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# without_a_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:661](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:661)

```cpp
// cylinder_swept.stp with its surface of revolution turned into a kind that is not read, so that
// nothing says how far the face reaches.
std::string without_a_box(const fs::path& dir) {
  std::string text = read_file(data("cylinder_swept.stp"));
  const std::string kind = "SURFACE_OF_REVOLUTION";
  text.replace(text.find(kind), kind.size(), "OFFSET_SURFACE");
  fs::create_directories(dir);
  const fs::path path = dir / "without_a_box.stp";
  std::ofstream(path, std::ios::binary) << text;
  return path.string();
}
```
<!-- context:end -->

## Connections
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[data()_1]] - `calls` [EXTRACTED]
- [[path_6]] - `references` [EXTRACTED]
- [[read_file()_2]] - `calls` [EXTRACTED]
- [[string_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212