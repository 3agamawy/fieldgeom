// The solid that the shape of a tool sweeps along straight moves, as a field
// (docs/ARCHITECTURE.md, sections 3.2 and 8; docs/specs/PHASE_2_M1.md, C1 and #31).
//
// Sign convention: NEGATIVE inside.
//
// The field at a point is the least distance to the tool over every place the tool takes. Outside
// the swept solid that is the true distance. Inside it is only the deepest the point lies in the
// tool at one place, which is never deeper than the point lies in the swept solid: there the
// value is an upper bound of the signed distance, and says so. A point of the surface found near
// the answer lifts it to a value with both ends (see SweptSample::has_closest).
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include "fieldgeom/core/distance_class.h"
#include "fieldgeom/core/interval.h"
#include "fieldgeom/core/ivec.h"
#include "fieldgeom/core/vec.h"
#include "fieldgeom/sweep/move_index.h"
#include "fieldgeom/sweep/profile.h"

namespace fg::sweep {

// One straight move: where the tip of the tool is at its start and at its end. The axis of the
// tool is +z of the frame the moves are given in, all along the move.
struct Move {
  Vec3 from;
  Vec3 to;
  friend constexpr bool operator==(const Move&, const Move&) = default;
};

// The least distance of one stage over one move, enclosed, and where along the move (0 to 1) the
// least was seen. `at` is a guide, never a part of a bound.
struct Least {
  Interval value;
  double at = 0.0;
};

// How the least over one move is found. Behind an interface, so that another way can take its
// place (the method for curved moves comes with C3).
class SweepMethod {
 public:
  virtual ~SweepMethod() = default;
  // `q` is the point as seen from the start of the move (the point minus Move::from) and `m` the
  // move (to minus from). Encloses the least, over t in [0, 1], of stage_distance at q - t m.
  virtual Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
  // The same for a box of points: encloses the least of every one of them.
  virtual Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
  // What the field of one stage over one move promises.
  virtual DistanceClass distance_class() const = 0;
};

// The method for straight moves. A stage is convex, so its distance along a straight move is a
// convex function of t. A move across the axis has its least in closed form. For any other move
// the place of the least is looked for with plain numbers, by the sign of the slope. The upper
// end is the distance at that place, which is a place the tool does take. The lower end comes
// from a plane that the stage lies behind at every place of the move (stage_support): no point
// of the move can be nearer than the plane allows. Both ends hold wherever the search ended, and
// they meet where it ended at the least (docs/specs/C2.md).
const SweepMethod& linear_move_sweep();
// The method of the first milestone, kept to check the one above against: a move that is not
// level is sampled, and chords through the samples bound the function from below between them.
const SweepMethod& chord_move_sweep();

struct SweptSample {
  // The field at the point. When lower_ok, the true signed distance to the swept solid is at
  // least value.lo(); when upper_ok, at most value.hi().
  Interval value;
  bool lower_ok = false;
  bool upper_ok = true;
  // When has_closest: a box that contains a point lying exactly on the surface of the swept
  // solid. One end of the box was found inside the solid and the other outside it.
  IVec3 closest;
  bool has_closest = false;
  Vec3 gradient;            // unit vector, the direction in which the field grows
  std::uint32_t move = 0;   // the move the answer comes from
  std::uint32_t stage = 0;  // the stage of the tool the answer comes from
};

struct SweptRange {
  Interval value;  // encloses the field at every point of the box
  bool lower_ok = false;
  bool upper_ok = true;
};

// The plain field at a point: the least distance to the tool over every place it takes, and the
// move and stage it comes from. It is what eval() starts from, before it looks for a point of
// the surface, and what the float32 kernel answers (sweep/kernel32.h).
struct SweptField {
  Interval value;
  std::uint32_t move = 0;
  std::uint32_t stage = 0;
};

// What one answer cost: the entries (a stage on a move) that were asked, and the boxes of the
// index that were looked at on the way.
struct Asked {
  std::uint64_t entries = 0;
  std::uint64_t boxes = 0;
  std::vector<Entry>* which = nullptr;  // when set: every entry that was asked is added to it
};

class Swept {
 public:
  // Null, with `why` filled in, when the tool or a move cannot be used: see problem_of(), and
  // every move must have finite ends. At least one move.
  static std::shared_ptr<const Swept> make(Profile tool, std::vector<Move> moves,
                                           std::string* why = nullptr);

  // The index is walked from the root, the nearer branch first. A branch or an entry whose
  // rounded box is certainly farther than the best answer so far is not asked. That changes no
  // bit of the answer: the lower end of every entry is never below what its rounded box says,
  // and of two entries with the same upper end the one with the lower move, then the lower
  // stage, is named.
  SweptSample eval(const Vec3& p) const { return sample(p, cull_); }
  SweptRange range(const IVec3& box) const { return over(box, cull_); }
  // The same with every entry asked, in the order of the moves. For the tests that compare the
  // two.
  SweptSample eval_all(const Vec3& p) const { return sample(p, false); }
  SweptRange range_all(const IVec3& box) const { return over(box, false); }
  // The plain field, with the index and with every entry asked. The same bits.
  SweptField field(const IVec3& p) const { return plain_field(p, cull_); }
  SweptField field_all(const IVec3& p) const { return plain_field(p, false); }

  const Profile& tool() const { return tool_; }
  std::span<const Move> moves() const { return moves_; }
  // By move: to - from, as the answers take it. Where that difference is a float64 number it is
  // that number, so a move at one height is known to be level.
  std::span<const IVec3> spans() const { return spans_; }
  const Box3& bounds() const { return bounds_; }                  // contains the whole swept solid
  const std::array<std::uint8_t, 32>& id() const { return id_; }  // a hash of tool and moves
  // The same tool along the first `count` moves only. Null when count is 0 or too large.
  std::shared_ptr<const Swept> first(std::size_t count) const;
  // The same swept solid, whose eval() and range() ask every move. The same id.
  std::shared_ptr<const Swept> asking_every_move() const;
  // What the plain field at a point costs with the index. For reports, and for the check that
  // asks every entry the index left out: `which` then gets the entries that were asked.
  Asked asked(const Vec3& p, std::vector<Entry>* which = nullptr) const;
  // The index of the moves, for a backend that walks it itself.
  const MoveIndex& index() const { return *index_; }
  // The lowest number of a move whose rounded box reaches into `box`, and moves().size() when none
  // does: no move before it can have cut there.
  std::size_t first_move_in(const IVec3& box) const;

 private:
  struct Plain {
    Interval value;
    std::uint32_t move = 0;
    std::uint32_t stage = 0;
    double at = 0.0;
  };
  Swept() = default;
  Plain plain(const IVec3& p, bool cull, Asked* count = nullptr) const;
  SweptField plain_field(const IVec3& p, bool cull) const {
    const Plain f = plain(p, cull);
    return {f.value, f.move, f.stage};
  }
  SweptSample sample(const Vec3& p, bool cull) const;
  SweptRange over(const IVec3& box, bool cull) const;

  Profile tool_;
  std::vector<Move> moves_;
  std::vector<IVec3> spans_;                // by move: to - from
  std::shared_ptr<const MoveIndex> index_;  // over every stage on every move
  Box3 bounds_;
  std::array<std::uint8_t, 32> id_{};
  bool cull_ = true;
};

}  // namespace fg::sweep
