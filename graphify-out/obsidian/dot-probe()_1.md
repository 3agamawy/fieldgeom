---
source_file: "tests/api_test.cpp"
type: "code"
community: "Community 212"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# .probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:57)

```cpp
  fg::io::Probe probe(fg::io::ByteSource& source) const override {
    char head[10] = {};
    const std::size_t n = source.read_at(0, head);
    return {std::string_view(head, n) == "TESTFORMAT", "a test"};
  }
```
<!-- context:end -->

## Connections
- [[dot-read_at()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[Probe]] - `references` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212