// Built in place of brick_engine.cu when there is no CUDA toolkit.
#include "fieldgeom/gpu/brick_engine.h"
#include "fieldgeom/gpu/interval_probe.h"

namespace fg::gpu {

std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks&, std::string& why, int,
                                                 std::size_t) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables&, double&,
                                                std::string& why, int, std::size_t) {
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
std::size_t free_memory(int) { return 0; }
bool short_of_memory(const std::string&) { return false; }
void* pinned(std::size_t) { return nullptr; }
void unpin(void*) {}
bool interval_probe(IntervalOp, std::span<const Bounds<float>>, std::span<const Bounds<float>>,
                    std::span<Bounds<float>>, std::string& why, int) {
  why = "built without the CUDA toolkit";
  return false;
}
bool interval_probe(IntervalOp, std::span<const Bounds<double>>, std::span<const Bounds<double>>,
                    std::span<Bounds<double>>, std::string& why, int) {
  why = "built without the CUDA toolkit";
  return false;
}

}  // namespace fg::gpu
