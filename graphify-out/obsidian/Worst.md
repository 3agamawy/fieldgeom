---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 211"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# Worst

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curvature_test.cpp]] · [tests/curvature_test.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp:42)

```cpp
struct Worst {
  double error = 0.0;
  int answers = 0;
  void take(const Curvature& c, double k1, double k2, const char* what) {
    EXPECT_TRUE(c.found) << what << ": " << c.why;
    if (!c.found) return;
    EXPECT_EQ(c.by, CurvatureBy::ClosedForm) << what;
    EXPECT_EQ(c.evaluations, 1U) << what;
    const double e = std::max(relative(c.k1, k1), relative(c.k2, k2));
    EXPECT_LE(e, 1e-12) << what << ": k1 " << c.k1 << " for " << k1 << ", k2 " << c.k2 << " for "
                        << k2;
    // The directions lie along the surface and are square to each other.
    EXPECT_NEAR(dot(c.d1, c.normal), 0.0, 1e-12) << what;
    EXPECT_NEAR(dot(c.d2, c.normal), 0.0, 1e-12) << what;
    EXPECT_NEAR(dot(c.d1, c.d2), 0.0, 1e-12) << what;
    EXPECT_NEAR(norm(c.d1), 1.0, 1e-12) << what;
    error = std::max(error, e);
    ++answers;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-take()_4]] - `method` [EXTRACTED]
- [[answers]] - `defines` [EXTRACTED]
- [[curvature_test.cpp]] - `contains` [EXTRACTED]
- [[error_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211