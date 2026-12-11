---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# Writer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:316](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:316)

```cpp
struct Writer {
  std::string out;
  bool no_cone = false;  // a cone that is grown: its rounded corners have no short formula

  // A leaf or an offset is a sum: it needs brackets behind a minus.
  static bool is_sum(const Term& t, bool exact) {
    if (t.op == Op::Grow) return true;
    if (t.op != Op::Leaf) return false;
    return exact || !(t.kind == Kind::Box || t.kind == Kind::Cylinder || t.kind == Kind::Cone);
  }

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
      case Kind::Box: {
        // The sides in an order of their own: a box turned a quarter, with two of its sizes
        // changed over, is the same box and gets the same text (step #4).
        std::array<std::pair<Vec3, double>, 3> sides{std::pair{f.x, s[0]}, std::pair{f.y, s[1]},
                                                     std::pair{f.z, s[2]}};
        std::stable_sort(sides.begin(), sides.end(), [](const auto& a, const auto& b) {
          return comes_before(a.first, b.first);
        });
        return most(
            {beyond(sides[0].first, sides[0].second), beyond(sides[1].first, sides[1].second),
             beyond(sides[2].first, sides[2].second)},
            exact);
      }
      case Kind::Cylinder:
        return most({from_axis(f) + plus(-s[0]), beyond(f.z, s[1])}, exact);
      case Kind::Capsule:
        return "sqrt(" + squared(from_axis(f)) + " + max(" + beyond(f.z, s[1]) + ", 0)^2)" +
               plus(-s[0]);
      case Kind::Cone: {
        no_cone = no_cone || exact;
        // A cone can be written from either end. The text counts along one direction of the
        // axis, whichever end the leaf starts from (step #4).
        const bool round = turned_round(f.z);
        const double k = (round ? -0.5 : 0.5) * (s[1] - s[0]) / s[2];
        const std::string slope = number(std::fabs(k), 1e12);
        const std::string side =
            "(" + from_axis(f) + (k > 0.0 ? " - " : " + ") + (slope == "1" ? "(" : slope + "*(") +
            along(round ? -f.z : f.z, f.origin, false) + ")" + plus(-0.5 * (s[0] + s[1])) + ")/" +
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

  static std::string comment(const std::string& name) {
    if (name.empty()) return "\n";
    std::string clean = name;
    for (char& c : clean) c = static_cast<unsigned char>(c) < 0x20 ? ' ' : c;
    return "  # " + clean + "\n";
  }

  // `exact`: an offset above needs the true distance, not only the side.
  void write(const Term& t, const std::string& before, const std::string& after, std::size_t indent,
             const std::string& outer_name, bool exact) {
    const std::string& name = outer_name.empty() ? t.name : outer_name;
    const Term* in = t.in.empty() ? nullptr : &t.in[0];
    if ((t.op == Op::Min || t.op == Op::Max) && t.in.size() == 1) {
      // Looked through, with what is behind a minus kept in brackets.
      return write(*in, before + "(", ")" + after, indent, name, exact);
    }
    if (t.op == Op::Negate) {
```
*… 16 more lines: [src/graph/fingerprint.cpp:316-411](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:316)*
<!-- context:end -->

## Connections
- [[dot-comment()]] - `method` [EXTRACTED]
- [[dot-is_sum()]] - `method` [EXTRACTED]
- [[dot-leaf()_1]] - `method` [EXTRACTED]
- [[dot-write()_1]] - `method` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[no_cone]] - `defines` [EXTRACTED]
- [[out_3]] - `defines` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131