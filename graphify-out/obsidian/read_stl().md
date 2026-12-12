---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# read_stl()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:101)

```cpp
bool read_stl(std::string_view bytes, TriangleMesh& out, std::string& why) {
  out = {};
  // A binary file says how many triangles it has, and its size must fit. Some start with "solid"
  // too, so the size is asked first.
  std::uint64_t count = 0;
  if (bytes.size() >= 84) {
    for (std::size_t b = 0; b < 4; ++b) {
      count |= static_cast<std::uint64_t>(static_cast<unsigned char>(bytes[80 + b])) << (8 * b);
    }
  }
  bool ok = false;
  if (bytes.size() >= 84 && bytes.size() >= 84 + 50 * count &&
      (bytes.size() == 84 + 50 * count || bytes.substr(0, 5) != "solid")) {
    ok = read_binary(bytes, static_cast<std::size_t>(count), out, why);
  } else if (bytes.substr(0, 5) == "solid") {
    ok = read_text(bytes, out, why);
  } else {
    why = bytes.size() >= 84 ? "the file is cut short" : "it is not an STL file";
  }
  if (ok && out.triangles.empty()) {
    why = "it holds no triangles";
    ok = false;
  }
  if (!ok) out = {};
  return ok;
}
```
<!-- context:end -->

## Connections
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[read_binary()]] - `calls` [EXTRACTED]
- [[read_text()]] - `calls` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[string_view_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104