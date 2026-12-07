---
source_file: "apps/fg/model.cpp"
type: "code"
community: "Community 175"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# edited()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgmodel.cpp]] · [apps/fg/model.cpp:24](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.cpp:24)

```cpp
// The shape of `file` after the edits, as the text of a shape file. False: `err` says why.
bool edited(const std::string& file, const std::vector<std::string>& sets,
            const std::string& command, std::string& text, std::vector<std::string>& edits,
            std::string& err) {
  const auto refuse = [&](const std::string& why) {
    err += command + ": " + why + "\n";
    return false;
  };
  std::ifstream in(file, std::ios::binary);
  if (!in) return refuse("cannot open \"" + file + "\"");
  std::ostringstream all;
  all << in.rdbuf();
  const std::string bytes = all.str();
  if (!graph::looks_like_shape(bytes)) {
    return refuse("\"" + file + "\" is not a shape file: only a shape file has parameters to set");
  }
  graph::Shape shape;
  Diagnostics found;
  if (!graph::from_json(bytes, shape, found)) {
    for (const Diagnostic& d : found.items())
      err += command + ": " + d.code + ": " + d.message + "\n";
    return refuse("\"" + file + "\" cannot be read, so nothing in it can be set");
  }

  std::vector<graph::Command> commands;
  for (const std::string& set : sets) {
    const std::size_t eq = set.find('=');
    if (eq == std::string::npos || eq == 0 || eq + 1 == set.size()) {
      return refuse("--set takes name=value, not \"" + set + "\"");
    }
    const std::string name = set.substr(0, eq);
    std::string_view number = std::string_view(set).substr(eq + 1);
    if (number.front() == '+') number.remove_prefix(1);
    double value = 0.0;
    const auto r = std::from_chars(number.data(), number.data() + number.size(), value);
    if (r.ec != std::errc() || r.ptr != number.data() + number.size() || !std::isfinite(value)) {
      return refuse("\"" + set.substr(eq + 1) + "\" is not a number");
    }
    const graph::Param* param = nullptr;
    for (const graph::Param& p : shape.graph.params()) {
      if (p.name != name) continue;
      if (param != nullptr) return refuse("the shape has more than one parameter \"" + name + "\"");
      param = &p;
    }
    if (param == nullptr) return refuse("the shape has no parameter \"" + name + "\"");
    commands.push_back(graph::SetParam{param->id, value});
    edits.push_back("parameter \"" + name + "\": " + text_of(param->value) + " -> " +
                    text_of(value));
  }
  if (!graph::apply(shape, commands, found)) {
    for (const Diagnostic& d : found.items())
      err += command + ": " + d.code + ": " + d.message + "\n";
    return refuse("the edit was refused, and nothing was changed");
  }
  text = graph::to_json(shape);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-params()]] - `calls` [INFERRED]
- [[fgmodel.cpp]] - `contains` [EXTRACTED]
- [[load_model()]] - `calls` [EXTRACTED]
- [[string_29]] - `references` [EXTRACTED]
- [[text_of()_2]] - `calls` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175