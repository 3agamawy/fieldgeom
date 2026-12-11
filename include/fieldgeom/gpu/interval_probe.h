// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// fieldgeom/core/interval_math.h, run on the GPU: the way a test sees what the device's directed
// rounding gives. Nothing of the engine's own answers goes through here.
#pragma once

#include <cstdint>
#include <span>
#include <string>

#include "fieldgeom/core/interval_math.h"

namespace fg::gpu {

enum class IntervalOp : std::uint32_t { Add = 0, Sub = 1, Mul = 2, Div = 3, Sqrt = 4 };

// out[i] = op(a[i], b[i]), worked out on the GPU. Sqrt reads a only. The three lists are of one
// length. False, with `why`: there is no GPU, or it failed.
bool interval_probe(IntervalOp op, std::span<const Bounds<float>> a,
                    std::span<const Bounds<float>> b, std::span<Bounds<float>> out,
                    std::string& why, int device = 0);
bool interval_probe(IntervalOp op, std::span<const Bounds<double>> a,
                    std::span<const Bounds<double>> b, std::span<Bounds<double>> out,
                    std::string& why, int device = 0);

}  // namespace fg::gpu
