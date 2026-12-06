---
source_file: "src/api/engine.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# ImporterRegistry::find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImporterRegistry::find` · in [[engine.cpp]] · [src/api/engine.cpp:216](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:216)

```cpp
const io::Importer* ImporterRegistry::find(io::ByteSource& source) const {
  for (const auto& i : importers_) {
    if (i->probe(source).recognized) return i.get();
  }
  const std::string name = source.name();
  const std::size_t dot = name.rfind('.');
  if (dot == std::string::npos) return nullptr;
  std::string extension = name.substr(dot + 1);
  for (char& c : extension) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  for (const auto& i : importers_) {
    const std::vector<std::string> known = i->info().extensions;
    if (std::find(known.begin(), known.end(), extension) != known.end()) return i.get();
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-name()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[Importer]] - `references` [EXTRACTED]
- [[ImporterRegistry]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity