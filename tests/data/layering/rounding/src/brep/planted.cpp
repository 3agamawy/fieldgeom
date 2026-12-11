// A planted fault for the build check (tools/check_layering.cmake; docs/specs/STEPS_1_TO_7.md,
// mark 70): this file steps a float outward by itself, which only fieldgeom/core/interval_math.h
// may do. It is never compiled.
#include <cmath>

double wider(double x) { return std::nextafter(x, 1e300); }
