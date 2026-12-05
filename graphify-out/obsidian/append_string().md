---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# append_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:50)

```cpp
void append_string(std::string& out, std::string_view text) {
  out.push_back('"');
  for (const char c : text) {
    const auto code = static_cast<unsigned char>(c);
    if (c == '"') {
      out += "\\\"";
    } else if (c == '\\') {
      out += "\\\\";
    } else if (c == '\n') {
      out += "\\n";
    } else if (c == '\r') {
      out += "\\r";
    } else if (c == '\t') {
      out += "\\t";
    } else if (code < 0x20) {
      char buffer[8];
      std::snprintf(buffer, sizeof(buffer), "\\u%04x", static_cast<unsigned>(code));
      out += buffer;
    } else {
      out.push_back(c);
    }
  }
  out.push_back('"');
}
```
<!-- context:end -->

## Connections
- [[append_key()]] - `calls` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]
- [[to_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API