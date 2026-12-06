---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L455"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# .with()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:455](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:455)

```cpp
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
```
<!-- context:end -->

## Connections
- [[Box]] - `method` [EXTRACTED]
- [[replace_all()]] - `calls` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests