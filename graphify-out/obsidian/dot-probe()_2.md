---
source_file: "src/step/reader.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L609"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:609](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:609)

```cpp
  io::Probe probe(io::ByteSource& source) const override {
    char head[64];
    const std::size_t n = source.read_at(0, head);
    std::string_view text(head, n);
    if (text.starts_with("\xEF\xBB\xBF")) text.remove_prefix(3);
    while (!text.empty() && static_cast<unsigned char>(text.front()) <= ' ') text.remove_prefix(1);
    io::Probe p;
    p.recognized = text.starts_with("ISO-10303-21");
    if (p.recognized) p.detail = "an ISO 10303-21 exchange file";
    return p;
  }
```
<!-- context:end -->

## Connections
- [[dot-read_at()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[Probe]] - `references` [EXTRACTED]
- [[StepImporter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity