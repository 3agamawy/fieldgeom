---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Assembly Reader"
location: "L660"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# Reader::add_occurrence()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::add_occurrence` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:660](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:660)

```cpp
void Reader::add_occurrence(std::uint32_t parent, std::uint32_t child, const Transform& t,
                            std::string name, Inst source) {
  auto& components = out_.assembly.components;
  io::Occurrence o;
  o.component = child;
  o.to_parent = t;
  o.name = name.empty() ? components[child].name : std::move(name);
  o.source = src(source);
  components[parent].children.push_back(std::move(o));
}
```
<!-- context:end -->

## Connections
- [[dot-src()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Transform_1]] - `references` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[uint32_t_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader