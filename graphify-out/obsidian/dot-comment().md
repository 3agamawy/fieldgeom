---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 178"
location: "L341"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# .comment()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:341](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:341)

```cpp
  static std::string comment(const std::string& name) {
    if (name.empty()) return "\n";
    std::string clean = name;
    for (char& c : clean) c = static_cast<unsigned char>(c) < 0x20 ? ' ' : c;
    return "  # " + clean + "\n";
  }
```
<!-- context:end -->

## Connections
- [[dot-write()_1]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178