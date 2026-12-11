// `fg features`: what a shape is as a design.
//
// Not named features.h: this folder is on the include path, and a file of that name there is
// taken for the features.h of the C library on Linux.
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "fieldgeom/api/document.h"
#include "fieldgeom/api/scene.h"

namespace fg::cli {

// Usage:
//   fg features <file> [--set <name>=<value>]... [--json]
// Lists every feature with the state it is in now (and, when it is not ok, what failed, where
// and what to do), the datums, every surface as either in a feature or unrecognised, and every
// reference counted by how it was resolved.
// Exit code 2: a feature is changed, broken or missing, or the shape has errors.
int features(const std::vector<std::string>& args, std::string& out, std::string& err);

// What `fg features --json` prints for an open model, added to `out`: the one answer every
// client gives. `document`: the model with its edits, when the caller holds one. The round
// features of an import then show what each is now. Null: as the file was read.
void features_json(const std::shared_ptr<const api::Scene>& scene,
                   const std::shared_ptr<api::Document>& document, std::string& out);

}  // namespace fg::cli
