// A planted fault for the build check (tools/check_layering.cmake; docs/specs/STEPS_1_TO_7.md,
// mark 75): this file asks for an angle about an axis, which has a seam where it jumps from pi to
// minus pi. No module that answers a point may do that. It is never compiled.
#include <cmath>

double around(double x, double y) { return std::atan2(y, x); }
