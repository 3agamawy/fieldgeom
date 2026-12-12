---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L186"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# Line

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:186](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:186)

```cpp
// One line of an equation, read from left to right. After the first thing that does not fit
// nothing more is read.
class Line {
 public:
  explicit Line(std::string_view text) : s_(text) {}
  bool good() const { return good_; }
  void fail() { good_ = false; }
  bool done() {
    skip();
    return s_.empty();
  }
  bool take(std::string_view word) {
    skip();
    if (!s_.starts_with(word)) return false;
    s_.remove_prefix(word.size());
    return true;
  }
  void need(std::string_view word) { good_ = good_ && take(word); }
  double number(std::string_view name) {
    need(name);
    double v = 0.0;
    read(v);
    good_ = good_ && std::isfinite(v) && std::fabs(v) < 1e12;
    return good_ ? v : 0.0;
  }
  std::vector<double> list(std::string_view name) {
    std::vector<double> out;
    need(name);
    need("(");
    do {
      out.push_back(number(""));
    } while (good_ && take(","));
    need(")");
    return out;
  }
  Vec3 vector(std::string_view name) {
    const std::vector<double> v = list(name);
    good_ = good_ && v.size() == 3;
    return good_ ? Vec3{v[0], v[1], v[2]} : Vec3{};
  }
  // A number from 1 to `count`, as an index.
  std::uint32_t index(std::string_view letter, std::size_t count) {
    need(letter);
    std::uint32_t v = 0;
    read(v);
    good_ = good_ && v >= 1 && v <= count;
    return good_ ? v - 1 : 0;
  }
  Frame3 frame(Vec3 origin, Vec3 z, Vec3 x) {
    Frame3 f;
    double skew = 0.0;
    good_ = good_ && norm(z) > 0.5 && make_frame(origin, z, x, f, skew);
    return f;
  }
  Frame3 frame(Vec3 origin, Vec3 z) {
    good_ = good_ && norm(z) > 0.5;
    return good_ ? frame(origin, z, any_perpendicular(z / norm(z))) : Frame3{};
  }

 private:
  void skip() {
    while (!s_.empty() && s_.front() == ' ') s_.remove_prefix(1);
  }
  template <class T>
  void read(T& v) {
    skip();
    const auto r = std::from_chars(s_.data(), s_.data() + s_.size(), v);
    good_ = good_ && r.ec == std::errc();
    if (good_) s_.remove_prefix(static_cast<std::size_t>(r.ptr - s_.data()));
  }
  std::string_view s_;
  bool good_ = true;
};
```
<!-- context:end -->

## Connections
- [[dot-Line()]] - `method` [EXTRACTED]
- [[dot-done()]] - `method` [EXTRACTED]
- [[dot-fail()_4]] - `method` [EXTRACTED]
- [[dot-frame()_3]] - `method` [EXTRACTED]
- [[dot-good()]] - `method` [EXTRACTED]
- [[dot-index()_1]] - `method` [EXTRACTED]
- [[dot-list()_2]] - `method` [EXTRACTED]
- [[dot-need()]] - `method` [EXTRACTED]
- [[dot-number()_2]] - `method` [EXTRACTED]
- [[dot-read()]] - `method` [EXTRACTED]
- [[dot-skip()]] - `method` [EXTRACTED]
- [[dot-take()_3]] - `method` [EXTRACTED]
- [[dot-vector()]] - `method` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_bspline()]] - `references` [EXTRACTED]
- [[read_conic()]] - `references` [EXTRACTED]
- [[read_edge()]] - `references` [EXTRACTED]
- [[read_face()]] - `references` [EXTRACTED]
- [[read_spline()]] - `references` [EXTRACTED]
- [[read_swept()]] - `references` [EXTRACTED]
- [[s_]] - `defines` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243