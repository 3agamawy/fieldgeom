---
source_file: "tests/stl_test.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# stl_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/stl_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stl_test.cpp) · 113 lines

Recent commits:

- 2026-12-08 · `0845ddc94` · io: read STL scans, text and binary

Opening comment:

```cpp
// STL files, read to be compared with a field (docs/specs/P4.md, mark 47).
```

> [!abstract]- Full source (113 lines)
> ```cpp
> // STL files, read to be compared with a field (docs/specs/P4.md, mark 47).
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
> #include <string>
>
> #include "fieldgeom/io/stl.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::io::TriangleMesh;
>
> // A square of two triangles, 10 mm a side.
> const char* const kText =
>     "solid plate\n"
>     " facet normal 0 0 1\n  outer loop\n   vertex 0 0 0\n   vertex 1e1 0 0\n   vertex 10 +10 0\n"
>     "  endloop\n endfacet\n"
>     " facet normal 0 0 1\n  outer loop\r\n   vertex 0 0 0\n   vertex 10 10 0\n   vertex 0 10 0\n"
>     "  endloop\n endfacet\n"
>     "endsolid plate\n";
>
> std::string binary(const TriangleMesh& m, const char* title = "solid by a program") {
>   std::string out(80, '\0');
>   std::memcpy(out.data(), title, std::strlen(title));
>   const auto count = static_cast<std::uint32_t>(m.triangles.size() / 3);
>   out.append(reinterpret_cast<const char*>(&count), 4);
>   for (std::uint32_t t = 0; t < count; ++t) {
>     float v[12] = {};
>     for (std::size_t k = 0; k < 3; ++k) {
>       const Vec3& p = m.points[m.triangles[3 * t + k]];
>       v[3 + 3 * k] = static_cast<float>(p.x);
>       v[4 + 3 * k] = static_cast<float>(p.y);
>       v[5 + 3 * k] = static_cast<float>(p.z);
>     }
>     out.append(reinterpret_cast<const char*>(v), 48);
>     out.append(2, '\0');
>   }
>   return out;
> }
>
> double area(const TriangleMesh& m) {
>   double sum = 0.0;
>   for (std::size_t i = 0; i < m.triangles.size(); i += 3) {
>     const Vec3& a = m.points[m.triangles[i]];
>     sum += 0.5 * norm(cross(m.points[m.triangles[i + 1]] - a, m.points[m.triangles[i + 2]] - a));
>   }
>   return sum;
> }
>
> TEST(Stl, ReadsTextAndBinaryTheSame) {
>   TriangleMesh text;
>   std::string why;
>   ASSERT_TRUE(fg::io::read_stl(kText, text, why)) << why;
>   EXPECT_EQ(text.points.size(), 4u);
>   EXPECT_EQ(text.triangles.size(), 6u);
>   EXPECT_DOUBLE_EQ(area(text), 100.0);
>   // Some programs begin a binary file with the word of a text file.
>   for (const char* title : {"solid by a program", "by a program"}) {
>     TriangleMesh raw;
>     ASSERT_TRUE(fg::io::read_stl(binary(text, title), raw, why)) << why;
>     EXPECT_EQ(raw.triangles, text.triangles);
>     EXPECT_EQ(raw.points.size(), 4u);
>     EXPECT_DOUBLE_EQ(area(raw), 100.0);
>   }
> }
>
> TEST(Stl, RefusesWhatItIsNot) {
>   TriangleMesh good;
>   TriangleMesh m;
>   std::string why;
>   ASSERT_TRUE(fg::io::read_stl(kText, good, why));
>   const std::string raw = binary(good, "by a program");
>   const std::string text = kText;
>   for (const std::string& bad :
>        {std::string(), std::string("ISO-10303-21;"), raw.substr(0, raw.size() - 1),
>         raw.substr(0, 90), text.substr(0, text.size() - 20), std::string("solid\nendsolid\n"),
>         std::string("solid\nfacet\nvertex 1 2 x\nendsolid"),
>         std::string("solid\nfacet\nvertex 1 2 nan\nendsolid"), std::string("solid\nvertex 1 2"),
>         std::string(200, '\xff')}) {
>     why.clear();
>     EXPECT_FALSE(fg::io::read_stl(bad, m, why));
>     EXPECT_FALSE(why.empty());
>     EXPECT_TRUE(m.points.empty());
>     EXPECT_TRUE(m.triangles.empty());
>   }
> }
>
> TEST(Stl, CuttingTrianglesKeepsTheSurface) {
>   TriangleMesh m;
>   std::string why;
>   ASSERT_TRUE(fg::io::read_stl(kText, m, why));
>   fg::io::refine(m, 0.5, 100'000);
>   EXPECT_NEAR(area(m), 100.0, 1e-9);
>   double longest = 0.0;
>   for (std::size_t i = 0; i < m.triangles.size(); i += 3) {
>     for (std::size_t k = 0; k < 3; ++k) {
>       longest = std::max(
>           longest, norm(m.points[m.triangles[i + k]] - m.points[m.triangles[i + (k + 1) % 3]]));
>     }
>   }
>   EXPECT_LE(longest, 0.5);
>   for (const Vec3& p : m.points) EXPECT_EQ(p.z, 0.0);
>   // Never more than asked for.
>   ASSERT_TRUE(fg::io::read_stl(kText, m, why));
>   fg::io::refine(m, 1e-6, 1'000);
>   EXPECT_EQ(m.triangles.size() / 3, 1'000u);
>   EXPECT_NEAR(area(m), 100.0, 1e-9);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_37]] - `contains` [EXTRACTED]
- [[area()]] - `contains` [EXTRACTED]
- [[binary()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344