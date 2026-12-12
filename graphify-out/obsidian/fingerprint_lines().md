---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# fingerprint_lines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:114)

```cpp
int fingerprint_lines(const api::Scene& scene, bool equation, bool checking, std::string& out) {
  if (scene.import.file.format == "fieldgeom shape") return shape(scene, equation, checking, out);
  int code = 0;
  for (const api::SceneSolid& s : scene.solids) {
    const io::Part& part = scene.import.parts[s.part];
    const brep::Fingerprint print = brep::fingerprint(part.model, s.solid);
    out += "  " + print.code + "  " + (part.name.empty() ? "(no name)" : part.name);
    if (part.model.solids.size() > 1) out += ", solid " + std::to_string(s.solid + 1);
    if (!print.complete) {
      out += "  INCOMPLETE: " + print.missing;
      code = code == 0 ? 2 : code;
    }
    if (checking) {
      double worst = 0.0;
      const std::string bad = check(part.model, s.solid, *s.set, print, worst);
      if (!bad.empty()) {
        out += "  FAILED: " + bad;
      } else if (print.complete) {
        out += "  checked, " + short_number(worst) + " mm";
      } else {
        out += "  moves checked, the equation not";
      }
      code = bad.empty() ? code : 1;
    }
    out += "\n";
    if (equation) out += "\n" + print.equation + "\n";
  }
  return code;
}
```
<!-- context:end -->

## Connections
- [[Scene_14]] - `references` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[shape()]] - `calls` [EXTRACTED]
- [[short_number()]] - `calls` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186