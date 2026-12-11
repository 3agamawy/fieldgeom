// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Evaluating a program (docs/ARCHITECTURE.md, section 6). Every result says how far it can be
// trusted. With d the true signed distance:
//
//   certified   abs(value - d) <= error_bound
//   bound-only  abs(d) >= abs(value) - error_bound, and d has the sign of value wherever
//               abs(value) > error_bound. Nothing is promised about how much larger abs(d) is
//   unknown     no distance is promised. An infinite error_bound means not even the sign is known
//
// In every status the point is certainly inside when value < -error_bound and certainly outside
// when value > error_bound.
#pragma once

#include <cstdint>
#include <memory>
#include <span>

#include "fieldgeom/compile/program.h"
#include "fieldgeom/core/interval.h"
#include "fieldgeom/core/ivec.h"
#include "fieldgeom/core/patch_id.h"
#include "fieldgeom/core/vec.h"

namespace fg::eval {

enum class Status : std::uint8_t { Certified, BoundOnly, Unknown };
constexpr const char* to_string(Status s) {
  switch (s) {
    case Status::Certified:
      return "certified";
    case Status::BoundOnly:
      return "bound-only";
    case Status::Unknown:
      return "unknown";
  }
  return "?";
}

// Which surface a result belongs to: the provenance record of fieldgeom/core/patch_id.h, 64 bits.
// For a face of today it holds the node that owns the surface, the node's own face number, and the
// placement (an index into Program::instances). compile::patch_of forms it, and nothing in the
// evaluator reads it back: no value, bound or status depends on a record.
using PatchId = fg::PatchId;

struct Sample {
  double value = 0.0;        // field value in mm, negative inside
  double error_bound = 0.0;  // >= 0, mm; what it means depends on the status
  Vec3 gradient;             // gradient of the winning leaf, in world axes
  PatchId patch;             // the winning leaf and which of its faces
  Status status = Status::Unknown;
  friend constexpr bool operator==(const Sample&, const Sample&) = default;
};

struct Range {
  double lo = 0.0;  // lo <= f(x) <= hi for every x in the box
  double hi = 0.0;
};

// None: report what min and max give by themselves. Witness: also try the witness check
// (section 6.2), which turns many bounds into certified distances. Exact is reserved: until the
// search behind it exists it behaves like Witness.
enum class Certify : std::uint8_t { None, Witness, Exact };
struct EvalOptions {
  bool gradient = true;
  Certify certify = Certify::Witness;
  double exact_tolerance_mm = 0.0;
  std::uint32_t exact_budget = 0;
  // Above 0: a certified value may be off by up to this, on top of what the gaps of the file
  // allow. An engine with a graphics card then answers there (api::EngineConfig), and the bound
  // it states holds both. 0: the answers are those of the reference.
  double within_mm = 0.0;
  // A solid that is certainly farther than another one is not asked: it changes no bit of the
  // answer. true: every solid is asked, to check that.
  bool every_solid = false;
};

class Evaluator {
 public:
  virtual void eval(std::span<const Vec3> points, const EvalOptions& options,
                    std::span<Sample> out) const = 0;
  virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
  // How many points to ask for at once, so that a caller can look up in between.
  virtual std::size_t batch() const { return 8192; }
  virtual ~Evaluator() = default;
};

// Everything the reference backend knows about one point.
struct Detail {
  Sample sample;
  Interval field;  // contains the value of the min/max expression at the point
  Interval
      distance;  // contains the true signed distance; an end is infinite where nothing is known
  // When true, `closest` is a box that contains a point of the surface of the whole shape, and
  // no surface point is nearer than distance's bounds allow: the witness check passed.
  bool has_closest = false;
  IVec3 closest;
};
Detail evaluate(const compile::Program& program, const Vec3& p, const EvalOptions& options = {});
// Contains the value of the min/max expression at every point of the box.
Interval field_range(const compile::Program& program, const IVec3& box);

// The CPU reference backend: float64 intervals, one point at a time, a batch split over
// `threads` threads. What it returns does not depend on the number of threads.
std::unique_ptr<Evaluator> make_reference_evaluator(std::shared_ptr<const compile::Program> program,
                                                    unsigned threads = 1);

}  // namespace fg::eval
