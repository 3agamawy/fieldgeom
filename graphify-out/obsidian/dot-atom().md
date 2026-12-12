---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 312"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_312
---

# .atom()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:160](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:160)

```cpp
  double atom() {
    for (const bool least : {true, false}) {
      if (!word(least ? "min(" : "max(")) continue;
      double v = sum();
      while (take(',')) v = least ? std::min(v, sum()) : std::max(v, sum());
      EXPECT_TRUE(take(')'));
      return v;
    }
    const bool root = word("sqrt");
    const bool size = !root && word("abs");
    if (take('(')) {
      const double v = sum();
      EXPECT_TRUE(take(')'));
      return root ? std::sqrt(v) : size ? std::fabs(v) : v;
    }
    if (take('x')) return p_.x;
    if (take('y')) return p_.y;
    if (take('z')) return p_.z;
    char* end = nullptr;
    const double v = std::strtod(text_.c_str() + i_, &end);
    EXPECT_NE(end, text_.c_str() + i_) << text_.substr(i_, 40);
    if (end == text_.c_str() + i_) i_ = text_.size();
    i_ = std::max(i_, static_cast<std::size_t>(end - text_.c_str()));
    return v;
  }
```
<!-- context:end -->

## Connections
- [[dot-power()]] - `calls` [EXTRACTED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[dot-word()]] - `calls` [EXTRACTED]
- [[Formula_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_312