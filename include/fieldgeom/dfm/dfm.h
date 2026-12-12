// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Relations between bodies, and the questions a milled part is judged by (docs/specs/PHASE_1_5.md,
// step #11). Everything here is asked of the field through the queries of Phase 1. Nothing is
// cut, no path of a tool is made and no force is computed: this is geometry.
//
//   clearance()   the least distance between two bodies, as an interval that contains it
//   wall_at()     how thick the material is behind a point of the surface
//   thin_walls()  the faces where that is under a stated thickness
//   corners()     the inside corners, each with its radius, against the radius of an endmill
//   reach()       the faces a tool can get to from one direction, the fixture in the way or not
#pragma once

#include <cstdint>
#include <span>
#include <string>
#include <vector>

#include "fieldgeom/compile/program.h"
#include "fieldgeom/core/job.h"
#include "fieldgeom/core/patch_id.h"
#include "fieldgeom/core/vec.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/mesh/export.h"
#include "fieldgeom/view/witness.h"

namespace fg::dfm {

// A shape with the evaluator that answers for it.
struct Body {
  const compile::Program* program = nullptr;
  const eval::Evaluator* evaluator = nullptr;
};

// --------------------------------------------------------------------------------- clearance
enum class Relation : std::uint8_t {
  Unknown,   // the fields gave no certified distance: nothing is known
  Apart,     // the least distance is certainly above 0
  Touching,  // 0 is not excluded: they touch, or they are closer than `most`
  Cutting    // a point is certainly inside both
};
constexpr const char* to_string(Relation r) {
  switch (r) {
    case Relation::Unknown:
      return "unknown";
    case Relation::Apart:
      return "apart";
    case Relation::Touching:
      return "touching";
    case Relation::Cutting:
      return "cutting";
  }
  return "?";
}

struct ClearanceOptions {
  double tolerance = 0.01;         // mm: how narrow the interval is to become
  std::uint64_t most = 2'000'000;  // boxes looked at in one round. More: it stops and says so
};

struct Clearance {
  Relation relation = Relation::Unknown;
  // least <= the true least distance between the two bodies <= most. Apart and Touching only.
  double least = 0.0;
  double most = 0.0;
  Vec3 on_a;  // two points, one on each body, that are `most` apart or less
  Vec3 on_b;
  Vec3 inside_both;      // Cutting: a point that is certainly inside both
  bool reached = false;  // the interval is no wider than the tolerance asked
  std::uint64_t asked = 0;
  std::string note;
};

// The search keeps every box in which the middle of a closest pair may lie, and halves them
// until what is left proves the tolerance. For a point x, the larger of its distances to the two
// bodies is at least half the least distance between them, wherever x is: so a box whose middle
// is farther than that from one body, by more than the box's own size, holds no such middle.
Clearance clearance(const Body& a, const Body& b, const ClearanceOptions& options, JobContext& job);

// ---------------------------------------------------------------------------- wall thickness
struct Wall {
  bool found = false;
  double thickness = 0.0;  // along the inward normal, to the face on the other side
  double bound = 0.0;      // the true way through is within this of `thickness`
  Vec3 from;               // the point of the surface asked about
  Vec3 to;                 // where the line leaves the material
  PatchId face;
  PatchId opposite;
  std::string why;  // not found: why
};
// `p` is on the surface within `reach`. Nothing farther than `farthest` is looked at.
Wall wall_at(const Body& body, const Vec3& p, double farthest, double reach = 1e-3);

struct ThinWall {
  PatchId face;
  PatchId opposite;    // at the thinnest place
  double least = 0.0;  // the thinnest place found on the face
  double bound = 0.0;
  Vec3 at;
  std::uint32_t points = 0;  // points of the face that are under the thickness
};
struct Walls {
  double under = 0.0;
  std::vector<ThinWall> thin;  // thinnest first
  std::uint64_t points = 0;    // points looked at
  std::uint64_t skipped = 0;   // of them, not measured: at an edge, or the field had no answer
  std::uint64_t asked = 0;
  std::string note;
};
// For every point given (the cache of surface points gives them), the way through the material
// behind it, followed no farther than `under`. Each point is first put on the surface with the
// field. A point at an edge, whose way in runs along the next face, is not a wall and is counted
// in `skipped`.
Walls thin_walls(const Body& body, std::span<const view::Witness> points, double under,
                 JobContext& job);

// ----------------------------------------------------------------- inside corners and the tool
struct Corner {
  bool sharp = false;   // an edge between two faces. Otherwise a hollow round face
  double radius = 0.0;  // 0 for a sharp one
  PatchId a;
  PatchId b;  // sharp: the second face. Round: none
  Vec3 at;
  bool fits = false;  // the tool gets into it
  std::uint32_t points = 0;
  // Sharp ones: whether the two faces meet in an edge there could not be told. It stays listed.
  bool unsure = false;
};
struct Corners {
  double tool_radius = 0.0;
  Vec3 tool_way;                // of length 1: the axis of the tool
  std::vector<Corner> corners;  // the ones refused first, then by radius
  std::uint32_t refused = 0;
  std::uint64_t asked = 0;
};
// An inside corner is one that runs along the tool: a concave edge within `tilt` degrees of the
// tool's axis, or a wall that is hollow in the section square to the axis. A flat endmill leaves
// its own radius there, so a corner fits when its radius is at least the tool's. A concave edge
// square to the tool (the edge of a floor) is cut sharp by the end of the tool and is not listed.
// A concave edge is listed only where it is a real one. Where a round corner runs into a flat
// wall the two faces meet smoothly, but the place found for the line between them lies a little
// off it, and the crease finder lists an edge there. So every such place is looked at again: a
// real edge keeps its angle however near its two sides are taken, a smooth join loses it.
Corners corners(const Body& body, const mesh::Creases& creases,
                std::span<const view::Witness> points, double tool_radius, const Vec3& tool_way,
                double tilt = 5.0);

// ------------------------------------------------------------------------------------- reach
struct ReachOptions {
  // The tool comes along -way and leaves along +way. A point is reached when a straight line
  // from just above it leaves the part and the fixture along `way`, or along one of `rays`
  // directions on a cone of `cone` degrees around it when rays > 1.
  double cone = 0.0;
  std::uint32_t rays = 1;
  double lift = 0.0;  // how far above the point a line starts, mm. 0: 1/500 of the part's size
  // The lift is the fineness of the answer. A line counts as stopped when it comes within a
  // quarter of the lift of the part or the fixture. Where another face is nearer to the start
  // than the lift (the floor at the foot of a wall), the start moves away from it too, and the
  // straight way from the start back to the point must be free. What lies on the surface and is
  // thinner than half the lift is not seen.
};
struct FaceReach {
  PatchId face;
  std::uint32_t points = 0;
  std::uint32_t reached = 0;
  // Points no line could be started for: the start lies in the material, or the straight way
  // from it back to the point is not free (the foot of a wall, a gap thinner than the lift).
  // Nothing was learnt of them. They count as not reached in the share.
  std::uint32_t undecided = 0;
  bool has_unreached = false;  // reached < points
  Vec3 first_unreached;        // the first point of the face, in the order given, that is not
  bool has_stopped = false;    // a point whose lines started and were all stopped on their way
  Vec3 first_stopped;
  double share() const {
    return points == 0 ? 0.0 : static_cast<double>(reached) / static_cast<double>(points);
  }
};
struct Reach {
  Vec3 way;
  std::vector<FaceReach> faces;  // sorted by the record's bits
  std::uint32_t unreached = 0;   // faces at 0%
  std::uint64_t rays = 0;        // lines followed
  std::uint64_t asked = 0;
  double lift = 0.0;
  std::string note;
};
// `fixture` may have no program: then only the part is in the way.
Reach reach(const Body& part, const Body& fixture, std::span<const view::Witness> points,
            const Vec3& way, const ReachOptions& options, JobContext& job);

}  // namespace fg::dfm
