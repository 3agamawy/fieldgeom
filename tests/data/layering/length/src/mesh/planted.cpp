// Planted for the layering check: the engine does not call the C library's length of (x, y),
// which is not the same bits on every computer. It calls hypot2 of fieldgeom/core/vec.h.
#include <cmath>

double planted(double x, double y) { return std::hypot(x, y); }
