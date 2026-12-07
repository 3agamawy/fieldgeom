---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L357"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# code_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:357](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:357)

```cpp
std::string code_of(const Model& m, Counter& counter, const Frame3& frame, bool complete) {
  std::vector<Numbers> faces(m.faces.size());
  for (std::size_t i = 0; i < faces.size(); ++i) counter.face(m.faces[i], frame, faces[i]);
  std::sort(faces.begin(), faces.end());
  Sha256 hash;
  const auto put = [&](std::int64_t v) {
    std::array<std::uint8_t, 8> bytes{};
    for (std::size_t i = 0; i < 8; ++i) {
      bytes[i] = static_cast<std::uint8_t>(static_cast<std::uint64_t>(v) >> (8 * i));
    }
    hash.update(bytes);
  };
  for (const Numbers& f : faces) {
    put(static_cast<std::int64_t>(f.size()));
    for (const std::int64_t v : f) put(v);
  }
  const std::string hex = to_hex(hash.finish());
  std::string code = complete ? "FG1" : "FG1-PART";
  for (std::size_t i = 0; i < 32; i += 8) code += "-" + hex.substr(i, 8);
  return code;
}
```
<!-- context:end -->

## Connections
- [[Counter]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[Sha256]] - `references` [INFERRED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[string_49]] - `references` [EXTRACTED]
- [[to_hex()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41