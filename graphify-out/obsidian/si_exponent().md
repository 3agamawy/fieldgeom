---
source_file: "src/step/reader_units.cpp"
type: "code"
community: "Community 353"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# si_exponent()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_units.cpp]] · [src/step/reader_units.cpp:16](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_units.cpp:16)

```cpp
bool si_exponent(std::string_view prefix, int& exponent) {
  static constexpr std::pair<std::string_view, int> kPrefixes[] = {
      {"EXA", 18},  {"PETA", 15},  {"TERA", 12},   {"GIGA", 9},   {"MEGA", 6},   {"KILO", 3},
      {"HECTO", 2}, {"DECA", 1},   {"DECI", -1},   {"CENTI", -2}, {"MILLI", -3}, {"MICRO", -6},
      {"NANO", -9}, {"PICO", -12}, {"FEMTO", -15}, {"ATTO", -18}};
  for (const auto& [name, e] : kPrefixes) {
    if (name == prefix) {
      exponent = e;
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[reader_units.cpp]] - `contains` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353