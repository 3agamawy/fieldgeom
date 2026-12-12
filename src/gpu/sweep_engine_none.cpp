// Built in place of sweep_engine.cu when there is no CUDA toolkit.
#include "fieldgeom/gpu/sweep_engine.h"

namespace fg::gpu {

std::unique_ptr<SweepEngine> SweepEngine::create(const sweep::Packed&, std::string& why, int,
                                                 std::size_t) {
  why = "built without the CUDA toolkit";
  return nullptr;
}

}  // namespace fg::gpu
