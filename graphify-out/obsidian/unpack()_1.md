---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# unpack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:73)

```cpp
Unpacked unpack(const std::string& bytes) {
  Unpacked out;
  EXPECT_GT(bytes.size(), 8u);
  EXPECT_EQ(bytes.substr(0, 4), "FGB1");
  std::uint32_t length = 0;
  std::memcpy(&length, bytes.data() + 4, 4);
  EXPECT_EQ((8 + length) % 8, 0u);
  out.header = parse(bytes.substr(8, length));
  out.data = bytes.substr(8 + length);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-result()_2]] - `calls` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[Unpacked]] - `references` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43