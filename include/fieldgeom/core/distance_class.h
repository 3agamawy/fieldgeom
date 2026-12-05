// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What a field promises about distance, separately for the outside and the inside of its shape
// (docs/ARCHITECTURE.md, section 3.2). With f the field and d the true signed distance:
//   Exact       f = d on that side
//   LowerBound  f has the sign of d and |f| <= |d|: distances may be underestimated, never over
//   Unknown     only the sign of f means anything
#pragma once

#include <cstdint>

namespace fg {

enum class DistanceKind : std::uint8_t { Exact, LowerBound, Unknown };

struct DistanceClass {
  DistanceKind outside = DistanceKind::Exact;
  DistanceKind inside = DistanceKind::Exact;
  double lipschitz = 1.0;  // the field changes by at most this much per mm
  bool complete = true;    // false when part of the boundary is known only by a bounding volume
  friend constexpr bool operator==(const DistanceClass&, const DistanceClass&) = default;
};

constexpr DistanceKind weaker(DistanceKind a, DistanceKind b) { return a < b ? b : a; }
// "A lower bound at best": a lower bound when the input is at least that, otherwise unknown.
constexpr DistanceKind bound_at_best(DistanceKind a) {
  return a == DistanceKind::Unknown ? DistanceKind::Unknown : DistanceKind::LowerBound;
}

constexpr const char* to_string(DistanceKind k) {
  switch (k) {
    case DistanceKind::Exact:
      return "exact";
    case DistanceKind::LowerBound:
      return "lower bound";
    case DistanceKind::Unknown:
      return "unknown";
  }
  return "?";
}

}  // namespace fg
