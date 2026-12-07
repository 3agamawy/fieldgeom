// Built in place of brick_engine.cu when there is no CUDA toolkit.
#include "fieldgeom/gpu/brick_engine.h"

namespace fg::gpu {

std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks&, std::string& why) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables&, double&,
                                                std::string& why) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
void* pinned(std::size_t) { return nullptr; }
void unpin(void*) {}

}  // namespace fg::gpu
