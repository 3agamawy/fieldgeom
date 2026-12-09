---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L303"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# .leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:303](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:303)

```cpp
  std::string leaf(const Term& t, bool exact) {
    const Frame3& f = t.at;
    const auto& s = t.size;
    const auto beyond = [&](Vec3 d, double half) {
      return "abs(" + along(d, f.origin, true) + ")" + plus(-half);
    };
    switch (t.kind) {
      case Kind::Plane:
        return along(f.z, f.origin, false);
      case Kind::Sphere:
        return "sqrt(" + squared(along({1, 0, 0}, f.origin, true)) + " + " +
               squared(along({0, 1, 0}, f.origin, true)) + " + " +
               squared(along({0, 0, 1}, f.origin, true)) + ")" + plus(-s[0]);
      case Kind::Box:
        return most({beyond(f.x, s[0]), beyond(f.y, s[1]), beyond(f.z, s[2])}, exact);
      case Kind::Cylinder:
        return most({from_axis(f) + plus(-s[0]), beyond(f.z, s[1])}, exact);
      case Kind::Capsule:
        return "sqrt(" + squared(from_axis(f)) + " + max(" + beyond(f.z, s[1]) + ", 0)^2)" +
               plus(-s[0]);
      case Kind::Cone: {
        no_cone = no_cone || exact;
        const double k = 0.5 * (s[1] - s[0]) / s[2];
        const std::string slope = number(std::fabs(k), 1e12);
        const std::string side = "(" + from_axis(f) + (k > 0.0 ? " - " : " + ") +
                                 (slope == "1" ? "(" : slope + "*(") + along(f.z, f.origin, false) +
                                 ")" + plus(-0.5 * (s[0] + s[1])) + ")/" +
                                 number(std::sqrt(1.0 + k * k), 1e12);
        return most({side, beyond(f.z, s[2])}, false);
      }
      case Kind::Torus:
        return "sqrt((" + from_axis(f) + plus(-s[0]) + ")^2 + " +
               squared(along(f.z, f.origin, true)) + ")" + plus(-s[1]);
      default:
        return "0";
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-write()_1]] - `calls` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[along()_1]] - `calls` [EXTRACTED]
- [[from_axis()]] - `calls` [EXTRACTED]
- [[most()_1]] - `calls` [EXTRACTED]
- [[number()_4]] - `calls` [EXTRACTED]
- [[plus()]] - `calls` [EXTRACTED]
- [[squared()]] - `calls` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224