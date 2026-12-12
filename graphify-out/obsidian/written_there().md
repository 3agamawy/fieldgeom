---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# written_there()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:63](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:63)

```cpp
// The text with every point of three coordinates moved. Directions and 2D points stay.
std::string written_there(const std::string& text, std::size_t& moved) {
  static const std::string kWord = "CARTESIAN_POINT";
  std::string out;
  std::size_t at = 0;
  moved = 0;
  for (std::size_t word = text.find(kWord); word != std::string::npos;
       word = text.find(kWord, word + 1)) {
    // CARTESIAN_POINT('name',(x,y,z)): the coordinates are in the second bracket.
    const std::size_t open = text.find('(', text.find('(', word) + 1);
    const std::size_t close = text.find(')', open);
    if (open == std::string::npos || close == std::string::npos) break;
    double c[4] = {0, 0, 0, 0};
    int n = 0;
    for (const char* p = text.c_str() + open + 1; n < 4;) {
      char* end = nullptr;
      const double v = std::strtod(p, &end);
      if (end == p) break;
      c[n++] = v;
      p = end;
      while (*p == ' ' || *p == ',' || *p == '\r' || *p == '\n') ++p;
    }
    if (n != 3) continue;
    out.append(text, at, open + 1 - at);
    out += real(c[0] + kFar) + "," + real(c[1] + kFar) + "," + real(c[2] + kFar);
    at = close;
    ++moved;
  }
  out.append(text, at, std::string::npos);
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_45]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[real()_1]] - `calls` [EXTRACTED]
- [[size_t_60]] - `references` [EXTRACTED]
- [[string_128]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67