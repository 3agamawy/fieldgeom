---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 391"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_391
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curvature_test.cpp]] · [tests/curvature_test.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp:45)

```cpp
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
```
<!-- context:end -->

## Connections
- [[Curvature_3]] - `references` [EXTRACTED]
- [[Worst]] - `method` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[relative()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_391