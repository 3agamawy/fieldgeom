---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L433"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# Box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:433](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:433)

```cpp
// The generated box whose first edge, from (0, 0, 0) to (40, 0, 0), lies on a B-spline curve of
// degree 1, and the means to write another curve in that curve's place.
struct Box {
  std::string text;
  std::uint64_t curve = 0;  // the id of that curve
  std::string a, b;         // the ids of the points at the edge's two ends

  Box() {
    text = read_file("box_bspline.stp");
    const std::string key = "=B_SPLINE_CURVE_WITH_KNOTS('',1,(#";
    const std::size_t at = text.find(key);
    EXPECT_NE(at, std::string::npos);
    if (at == std::string::npos) return;
    const std::size_t hash = text.rfind('#', at);
    curve = std::stoull(text.substr(hash + 1, at - hash - 1));
    const std::size_t first = at + key.size();
    const std::size_t comma = text.find(",#", first);
    const std::size_t close = text.find(')', comma);
    a = text.substr(first, comma - first);
    b = text.substr(comma + 2, close - comma - 2);
  }

  // The file with `written` as that curve ("{A}" and "{B}" stand for the two end points) and
  // with `extra` instances added.
  std::string with(std::string written, const std::string& extra, bool same_sense = true) const {
    replace_all(written, "{A}", "#" + a);
    replace_all(written, "{B}", "#" + b);
    std::string t = text;
    const std::string start = "\n#" + std::to_string(curve) + "=";
    const std::size_t at = t.find(start);
    const std::size_t end = t.find(';', at);
    t.replace(at + start.size(), end - at - start.size(), written);
    if (!same_sense) {
      const std::string use = ",#" + std::to_string(curve) + ",.T.)";
      const std::size_t e = t.find(use);
      EXPECT_NE(e, std::string::npos);
      if (e != std::string::npos) t[e + use.size() - 3] = 'F';
    }
    t.insert(t.rfind("ENDSEC;"), extra);
    return t;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Box()]] - `method` [EXTRACTED]
- [[dot-with()]] - `method` [EXTRACTED]
- [[a_2]] - `defines` [EXTRACTED]
- [[b_2]] - `defines` [EXTRACTED]
- [[curve_4]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]
- [[text]] - `defines` [EXTRACTED]
- [[uint64_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests