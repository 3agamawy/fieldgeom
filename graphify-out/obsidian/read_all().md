---
source_file: "src/io/source.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# read_all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[source.cpp]] · [src/io/source.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp:65)

```cpp
bool read_all(ByteSource& source, std::uint64_t max_bytes, std::string& out) {
  out.clear();
  const std::uint64_t size = source.size();
  if (size > max_bytes) return false;
  out.resize(static_cast<std::size_t>(size));
  std::size_t done = 0;
  while (done < out.size()) {
    const std::size_t n =
        source.read_at(done, std::span<char>(out.data() + done, out.size() - done));
    if (n == 0) break;
    done += n;
  }
  if (done != out.size()) {
    out.clear();
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-read_at()]] - `calls` [INFERRED]
- [[dot-size()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[source.cpp]] - `contains` [EXTRACTED]
- [[string_19]] - `references` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity