// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A swept solid as the float32 kernel reads it (fieldgeom/sweep/kernel32.h): the stages, the
// moves and the index in flat lists, every number a float32 range that contains the float64 one.
// The lists go to the GPU as they are (fieldgeom/gpu/sweep_engine.h), and the same kernel runs
// on them on the processor.
#pragma once

#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include "fieldgeom/core/ivec.h"
#include "fieldgeom/core/vec.h"
#include "fieldgeom/sweep/kernel32.h"
#include "fieldgeom/sweep/sweep.h"

namespace fg::sweep {

class Packed {
 public:
  // `centre`: where the float32 numbers are counted from. Any place in or near the work does.
  // `block`: with one, the answers are those of that box less the swept solid, the stock after
  // the cut. Null: the swept solid alone.
  // Null, with `why`: a number does not fit float32.
  static std::shared_ptr<const Packed> make(const Swept& swept, const Vec3& centre,
                                            const Box3* block = nullptr,
                                            std::string* why = nullptr);

  // The lists, for the kernel. It is good while this object lives.
  f32::View view() const;
  std::span<const f32::Stage> stages() const { return stages_; }
  std::span<const f32::Move> moves() const { return moves_; }
  std::span<const f32::Node> nodes() const { return nodes_; }
  std::span<const f32::Entry> entries() const { return entries_; }
  bool has_block() const { return has_block_; }
  // The bytes of the lists.
  std::size_t bytes() const;

  // The kernel on the processor: out[i] answers queries[i]. `every`: every entry is asked.
  // What it gives does not depend on the number of threads.
  void answer(std::span<const f32::Query> queries, std::span<f32::Answer> out, bool every = false,
              unsigned threads = 1) const;

 private:
  Packed() = default;
  std::vector<f32::Stage> stages_;
  std::vector<f32::Move> moves_;
  std::vector<f32::Node> nodes_;
  std::vector<f32::Entry> entries_;
  f32::View frame_;  // the centre and the block. Its lists are not set
  bool has_block_ = false;
};

// A point as a query, and a box: its middle and half its sides, rounded up.
f32::Query query_of(const Vec3& p);
f32::Query query_of(const Box3& box);
// The answer as a float64 range. Nothing is rounded: every float32 number is a float64 number.
inline Interval range_of(const f32::Answer& a) {
  return Interval(static_cast<double>(a.lo), static_cast<double>(a.hi));
}

}  // namespace fg::sweep
