// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The swept solid of a tool on the GPU (docs/specs/C2.md, marks 172 to 174). It runs the kernel
// of fieldgeom/sweep/kernel32.h on the lists of a sweep::Packed. No CUDA header is needed to use
// it, and without the toolkit it still builds: create() then returns null and says why.
#pragma once

#include <cstddef>
#include <memory>
#include <span>
#include <string>

#include "fieldgeom/gpu/brick_engine.h"
#include "fieldgeom/sweep/kernel32.h"
#include "fieldgeom/sweep/packed.h"

namespace fg::gpu {

class SweepEngine {
 public:
  // Copies the lists of `packed` to the GPU, where they stay. `device` is below devices().
  // `limit`: the bytes the engine may take on the GPU for everything, or kNoLimit. Null, with
  // `why`: there is no GPU, it failed, or the lists are more than the limit (short_of_memory()
  // then says so).
  static std::unique_ptr<SweepEngine> create(const sweep::Packed& packed, std::string& why,
                                             int device = 0, std::size_t limit = kNoLimit);
  virtual ~SweepEngine() = default;
  // The bytes of the lists on the GPU.
  virtual std::size_t bytes() const = 0;
  // The bytes one query takes on the GPU while it is answered.
  static constexpr std::size_t kBytesAQuery =
      sizeof(sweep::f32::Query) + sizeof(sweep::f32::Answer);
  // out[i] answers queries[i], as sweep::f32::answer does. False: the GPU failed, or the limit
  // has no room for that many queries at once, and `why` says which. Then `out` means nothing.
  virtual bool answer(std::span<const sweep::f32::Query> queries, std::span<sweep::f32::Answer> out,
                      std::string& why) = 0;
  // The seconds the GPU worked in the last answer(), without the copies to and from it.
  virtual double seconds() const = 0;
};

}  // namespace fg::gpu
