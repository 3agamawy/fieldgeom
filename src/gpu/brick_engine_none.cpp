// Built in place of brick_engine.cu when there is no CUDA toolkit.
#include "fieldgeom/gpu/brick_engine.h"

namespace fg::gpu {

std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks&, std::string& why, int) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables&, double&,
                                                std::string& why, int) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
std::unique_ptr<BrickEngine> BrickEngine::empty(std::string& why, int) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
std::unique_ptr<BrickEngine> BrickEngine::join(std::vector<std::shared_ptr<BrickEngine>>,
                                               std::span<const Place>, std::string& why) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
int devices() { return 0; }
void* pinned(std::size_t) { return nullptr; }
void unpin(void*) {}

}  // namespace fg::gpu
