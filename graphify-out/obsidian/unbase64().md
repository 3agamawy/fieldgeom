---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L477"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# unbase64()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:477](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:477)

```cpp
// ------------------------------------------------------------------------------ slices
// Base64 text as bytes: the reverse of what the page's data is written with.
std::vector<unsigned char> unbase64(std::string_view text) {
  std::vector<unsigned char> out;
  std::uint32_t held = 0;
  int bits = 0;
  for (const char c : text) {
    int v = -1;
    if (c >= 'A' && c <= 'Z') v = c - 'A';
    if (c >= 'a' && c <= 'z') v = c - 'a' + 26;
    if (c >= '0' && c <= '9') v = c - '0' + 52;
    if (c == '+') v = 62;
    if (c == '/') v = 63;
    if (v < 0) continue;  // the padding
    held = (held << 6) | static_cast<std::uint32_t>(v);
    bits += 6;
    if (bits >= 8) {
      bits -= 8;
      out.push_back(static_cast<unsigned char>((held >> bits) & 0xff));
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_view_6]] - `references` [EXTRACTED]
- [[vector_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan