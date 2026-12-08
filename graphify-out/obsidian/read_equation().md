---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L355"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# read_equation()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:355](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:355)

```cpp
bool read_equation(std::string_view text, Model& out, std::string& why) {
  out = {};
  why.clear();
  out.solids.emplace_back();
  std::size_t row = 0;
  while (!text.empty()) {
    const std::size_t end = std::min(text.find('\n'), text.size());
    std::string_view s = text.substr(0, end);
    text.remove_prefix(std::min(end + 1, text.size()));
    if (s.ends_with('\r')) s.remove_suffix(1);
    ++row;
    const auto refuse = [&](const std::string& what) {
      why = "line " + std::to_string(row) + ": " + what;
      return false;
    };
    if (row == 1) {
      if (s != "fieldgeom fingerprint 1") return refuse("not a fingerprint of version 1");
      continue;
    }
    if (s.starts_with("status ")) {
      if (s != "status complete") return refuse("the equation is not complete");
      continue;
    }
    if (s.empty() || s.starts_with("#") || s.starts_with("code ")) continue;
    Line line(s);
    if (line.take("V")) {
      line.need(std::to_string(out.vertices.size() + 1) + " =");
      out.vertices.push_back({line.vector(""), {}});
    } else if (line.take("E")) {
      line.need(std::to_string(out.edges.size() + 1) + " =");
      read_edge(line, out);
    } else if (line.take("F")) {
      line.need(std::to_string(out.faces.size() + 1) + " =");
      read_face(line, out);
    } else {
      Shell shell;
      shell.is_void = line.take("cavity");
      if (!shell.is_void) line.need("shell");
      line.need("=");
      while (line.good() && !line.done()) {
        shell.faces.push_back(line.index("F", out.faces.size()));
      }
      out.solids[0].shells.push_back(std::move(shell));
    }
    if (!line.good() || !line.done()) return refuse("cannot be read");
  }
  if (out.solids[0].shells.empty()) {
    why = "the text holds no shell";
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Model_11]] - `references` [EXTRACTED]
- [[TEST()_16]] - `calls` [INFERRED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_edge()]] - `calls` [EXTRACTED]
- [[read_face()]] - `calls` [EXTRACTED]
- [[string_46]] - `references` [EXTRACTED]
- [[string_view_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243