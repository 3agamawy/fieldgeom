---
source_file: "tests/reader_fuzz_test.cpp"
type: "code"
community: "Expected Edge Data"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# corrupt()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_fuzz_test.cpp]] · [tests/reader_fuzz_test.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_fuzz_test.cpp:38)

```cpp
void corrupt(std::string& text, std::mt19937_64& rng) {
  static constexpr char kBytes[] = "#=(),;'.$*/\\ \n0123456789-+E.ABCDEFXYZ_\x01\x7F\xFF";
  const std::size_t changes = 1 + below(rng, 8);
  for (std::size_t c = 0; c < changes && !text.empty(); ++c) {
    const std::size_t at = below(rng, text.size());
    switch (below(rng, 6)) {
      case 0:  // one byte becomes another
        text[at] = kBytes[below(rng, sizeof kBytes - 1)];
        break;
      case 1:  // a stretch disappears
        text.erase(at, 1 + below(rng, 40));
        break;
      case 2:  // bytes appear
        text.insert(at, std::string(1 + below(rng, 4), kBytes[below(rng, sizeof kBytes - 1)]));
        break;
      case 3: {  // a stretch is repeated somewhere else
        const std::string piece = text.substr(at, 1 + below(rng, 200));
        text.insert(below(rng, text.size()), piece);
        break;
      }
      case 4: {  // a reference points somewhere else
        const std::size_t hash = text.find('#', at);
        if (hash != std::string::npos && hash + 1 < text.size()) {
          text[hash + 1] = static_cast<char>('0' + below(rng, 10));
        }
        break;
      }
      default:  // the file ends early
        if (below(rng, 4) == 0) text.resize(at);
        break;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[TEST()]] - `calls` [EXTRACTED]
- [[below()]] - `calls` [EXTRACTED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `contains` [EXTRACTED]
- [[string_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data