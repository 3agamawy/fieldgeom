// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks of an imported solid on the graphics card (docs/ARCHITECTURE.md, sections 7.5 and 11).
// It runs the same kernel as brep::evaluate and gives the same bits. No CUDA header is needed to
// use it, and without the toolkit it still builds: create() then returns null and says why.
#pragma once

#include <cstddef>
#include <memory>
#include <span>
#include <string>

#include "fieldgeom/brep/bricks.h"
#include "fieldgeom/core/vec.h"

namespace fg::gpu {

struct BrickTimes {
  double kernel = 0.0;  // seconds on the card
  double total = 0.0;   // seconds with both transfers
};

class BrickEngine {
 public:
  // Takes over bricks that the processor has built.
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why);
  // Builds them on the card, from brep::brick_tables(). The bits are those of brep::build_bricks().
  static std::unique_ptr<BrickEngine> build(const brep::brick::Tables& tables, double& seconds,
                                            std::string& why);
  virtual ~BrickEngine() = default;
  virtual std::string device() const = 0;
  // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
  virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
                        BrickTimes& times, std::string& why) = 0;
  // The bricks, back from the card. Bricks::set is left alone.
  virtual bool copy(brep::Bricks& out, std::string& why) = 0;
};

// Memory the card reads and writes without a copy in between. Null when there is none.
void* pinned(std::size_t bytes);
void unpin(void* memory);

}  // namespace fg::gpu
