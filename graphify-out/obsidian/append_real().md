---
source_file: "src/step/part21.cpp"
type: "code"
community: "Exchange-File Records"
location: "L1210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# append_real()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:1210](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:1210)

```cpp
void append_real(std::string& out, double d) {
  char buf[40];
  const auto r = std::to_chars(buf, buf + sizeof buf, d);
  const std::string_view s(buf, static_cast<std::size_t>(r.ptr - buf));
  out.append(s);
  // Keep reals recognizable: "2." and not "2".
  if (s.find_first_of(".en") == std::string_view::npos) out.push_back('.');
}
```
<!-- context:end -->

## Connections
- [[append_value()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records