---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 316"
location: "L367"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_316
---

# code_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:367](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:367)

```cpp
std::string code_of(const Model& m, Counter& counter, const Frame3& frame, bool complete) {
  std::vector<Numbers> faces(m.faces.size());
  for (std::size_t i = 0; i < faces.size(); ++i) counter.face(m.faces[i], frame, faces[i]);
  std::sort(faces.begin(), faces.end());
  Numbers all;
  for (const Numbers& f : faces) {
    all.push_back(static_cast<std::int64_t>(f.size()));
    all.insert(all.end(), f.begin(), f.end());
  }
  return fingerprint_code(complete ? "FG1" : "FG1-PART", all);
}
```
<!-- context:end -->

## Connections
- [[Counter]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model_23]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_2]] - `calls` [EXTRACTED]
- [[fingerprint_code()]] - `calls` [INFERRED]
- [[string_71]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_316