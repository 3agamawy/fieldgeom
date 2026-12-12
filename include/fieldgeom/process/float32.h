// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The float32 path of a cut as an evaluator (docs/specs/C2.md, item 4), so that the limits of
// memory and time of fieldgeom/eval/budget.h go around it as around any other: tiles that fit
// the memory, the way back to the reference, and faults that are caught.
#pragma once

#include <functional>
#include <memory>
#include <span>
#include <string>

#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/sweep/kernel32.h"

namespace fg::process {

// Runs the float32 kernel on a list of queries: sweep::Packed::answer on the processor, or
// gpu::SweepEngine::answer on a GPU. False, with `why`: it failed.
using Ask32 = std::function<bool(std::span<const sweep::f32::Query> queries,
                                 std::span<sweep::f32::Answer> out, std::string& why)>;

// The answers of `ask` as samples. The value is the middle of the range that came back and the
// error bound is half its width.
//
//   certified   where the field is certainly the true distance: inside the stock that was cut
//               (`stock`), or outside the swept solid (not `stock`)
//   bound-only  elsewhere
//   unknown     where a range came back without a finite end
//
// No witness is looked for, so the status is never stronger than the reference's. The float32
// path gives no gradient and no record yet: both are left empty.
//
// A failure of `ask` is thrown as std::runtime_error, which eval::evaluate_within catches.
std::unique_ptr<eval::Evaluator> make_float32_evaluator(Ask32 ask, bool stock);

}  // namespace fg::process
