---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Exchange-File Records"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .account()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::account` · in [[reader_impl.h]] · [src/step/reader_impl.h:200](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:200)

```cpp
  // --- accounting (reader.cpp) -----------------------------------------------------------------
  void account();
```

Defined at [src/step/reader.cpp:418](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:418):

```cpp
// Gives every instance that is still unseen its final state, reports what was not converted,
// and writes the census.
void Reader::account() {
  const Inst n = static_cast<Inst>(file_.instances.size());
  std::vector<Inst> stack;
  const auto spread = [&](State to) {
    while (!stack.empty()) {
      const Inst i = stack.back();
      stack.pop_back();
      for_each_ref(i, [&](Inst t) {
        if (state_[t] == State::Unseen) {
          state_[t] = to;
          stack.push_back(t);
        }
      });
    }
  };

  // 1. What only reported instances refer to shares their fate.
  for (Inst i = 0; i < n; ++i) {
    if (state_[i] == State::Reported) stack.push_back(i);
  }
  spread(State::Reported);

  // 2. Annotation, and the geometry that only annotation refers to, is ignored by design.
  for (Inst i = 0; i < n; ++i) {
    if (state_[i] != State::Unseen) continue;
    std::string_view l;
    if (role(i, &l) == Role::Ignored && l == "annotation") {
      state_[i] = State::Ignored;
      stack.push_back(i);
    }
  }
  spread(State::Ignored);

  // 3. Geometry the reader does not convert and types it does not know, where nothing that was
  // read led to them: one diagnostic per type, for the instances nothing else of this kind
  // refers to. What hangs below them shares their fate.
  std::vector<Inst> open;
  for (Inst i = 0; i < n; ++i) {
    if (state_[i] != State::Unseen) continue;
    const Role r = role(i);
    if (r == Role::Deferred || r == Role::Unsupported || r == Role::Unknown) open.push_back(i);
  }
  std::vector<std::uint8_t> covered(n, 0);
  std::vector<std::uint8_t> expanded(n, 0);
  for (Inst u : open) {
    if (expanded[u]) continue;
    expanded[u] = 1;
    stack.push_back(u);
    while (!stack.empty()) {
      const Inst i = stack.back();
      stack.pop_back();
      for_each_ref(i, [&](Inst t) {
        if (state_[t] != State::Unseen) return;
        covered[t] = 1;
        if (!expanded[t]) {
          expanded[t] = 1;
          stack.push_back(t);
        }
      });
    }
  }
  bool any_top = false;
  for (Inst u : open) any_top = any_top || !covered[u];
  struct Summary {
    std::uint64_t count = 0;
    Inst first = kNoInst;
  };
  std::map<std::string, Summary> summaries;
  for (Inst u : open) {
    if (covered[u] && any_top) continue;
    Summary& s = summaries[type_text(u)];
    if (s.count++ == 0) s.first = u;
  }
  for (const auto& [type, s] : summaries) {
    std::string_view l;
    const Role r = role(s.first, &l);
    const std::string many = std::to_string(s.count) + " instance(s) of " + type;
    const std::string where =
```
<!-- context:end -->

## Connections
- [[dot-classify()_1]] - `calls` [INFERRED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-for_each_ref()]] - `calls` [EXTRACTED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-run()_1]] - `calls` [EXTRACTED]
- [[dot-type_text()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records