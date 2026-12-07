// Shared by the two halves of the fingerprint. Not part of the interface.
#pragma once

#include <string>

#include "fieldgeom/brep/fingerprint.h"

namespace fg::brep {

// A curve whose numbers are there.
bool has_data(const Model& m, const Curve& c);

// The equation of the only solid of `m`, which is in its own frame already.
std::string equation_text(const Model& m, const Fingerprint& print);

}  // namespace fg::brep
