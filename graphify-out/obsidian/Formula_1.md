---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 254"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_254
---

# Formula

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:106](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:106)

```cpp
// Reads the text of a formula as a person would, and knows nothing of the graph.
class Formula {
 public:
  explicit Formula(const std::string& text) {
    bool note = false;
    for (const char c : text.substr(text.find('=') + 1)) {
      note = c == '\n' ? false : note || c == '#';
      if (!note && std::isspace(static_cast<unsigned char>(c)) == 0) text_ += c;
    }
  }
  double at(Vec3 p) {
    p_ = p;
    i_ = 0;
    const double v = sum();
    EXPECT_EQ(i_, text_.size()) << text_.substr(i_, 40);
    return v;
  }

 private:
  char now() const { return i_ < text_.size() ? text_[i_] : '\0'; }
  bool take(char c) { return now() == c ? (++i_, true) : false; }
  bool word(const std::string& w) {
    if (text_.compare(i_, w.size(), w) != 0) return false;
    i_ += w.size();
    return true;
  }
  double sum() {
    double v = product();
    for (;;) {
      if (take('+')) {
        v += product();
      } else if (take('-')) {
        v -= product();
      } else {
        return v;
      }
    }
  }
  double product() {
    if (take('-')) return -product();
    double v = power();
    for (;;) {
      if (take('*')) {
        v *= power();
      } else if (take('/')) {
        v /= power();
      } else {
        return v;
      }
    }
  }
  double power() {
    const double v = atom();
    return take('^') ? std::pow(v, atom()) : v;
  }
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
*… 5 more lines: [tests/shape_fingerprint_test.cpp:105-189](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:105)*
<!-- context:end -->

## Connections
- [[dot-Formula()]] - `method` [EXTRACTED]
- [[dot-at()_2]] - `method` [EXTRACTED]
- [[dot-atom()]] - `method` [EXTRACTED]
- [[dot-now()]] - `method` [EXTRACTED]
- [[dot-power()]] - `method` [EXTRACTED]
- [[dot-product()]] - `method` [EXTRACTED]
- [[dot-sum()]] - `method` [EXTRACTED]
- [[dot-take()_1]] - `method` [EXTRACTED]
- [[dot-word()]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[i_]] - `defines` [EXTRACTED]
- [[p__3]] - `defines` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_29]] - `references` [EXTRACTED]
- [[string_60]] - `references` [EXTRACTED]
- [[text__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_254