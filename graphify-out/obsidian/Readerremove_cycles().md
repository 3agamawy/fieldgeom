---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Exchange-File Records"
location: "L673"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::remove_cycles()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::remove_cycles` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:673](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:673)

```cpp
// A component must not contain itself. The uses that would close a circle are reported and
// left out.
void Reader::remove_cycles() {
  auto& components = out_.assembly.components;
  enum : std::uint8_t { kWhite, kGrey, kBlack };
  std::vector<std::uint8_t> colour(components.size(), kWhite);
  struct Level {
    std::uint32_t component;
    std::size_t next;
  };
  std::vector<Level> stack;
  bool removed = false;
  for (std::uint32_t root = 0; root < components.size(); ++root) {
    if (colour[root] != kWhite) continue;
    colour[root] = kGrey;
    stack.push_back({root, 0});
    while (!stack.empty()) {
      Level& top = stack.back();
      auto& children = components[top.component].children;
      if (top.next >= children.size()) {
        colour[top.component] = kBlack;
        stack.pop_back();
        continue;
      }
      io::Occurrence& o = children[top.next++];
      const std::uint32_t child = o.component;
      if (colour[child] == kGrey) {
        const std::string message =
            "\"" + o.name + "\" puts " +
            (components[child].name.empty() ? std::string("a component")
                                            : "\"" + components[child].name + "\"") +
            " inside itself, directly or through other components";
        const std::int64_t at = file_.find(o.source.entity_id);
        if (at >= 0) {
          diag(Severity::Error, "step.assembly_cycle", static_cast<Inst>(at), message,
               "this use is left out");
          reported(static_cast<Inst>(at));
        } else {
          diags_.add(Severity::Error, "step.assembly_cycle", o.source, 0, message,
                     "this use is left out");
        }
        o.component = kRemoved;
        removed = true;
      } else if (colour[child] == kWhite) {
        colour[child] = kGrey;
        stack.push_back({child, 0});
      }
    }
  }
  if (!removed) return;
  for (io::Component& c : components) {
    std::erase_if(c.children, [](const io::Occurrence& o) { return o.component == kRemoved; });
  }
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[ExchangeFile]] - `references` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records