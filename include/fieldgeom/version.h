// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Library version. The numbers come from the project() call in the top-level CMakeLists.txt.
#pragma once

namespace fg {

struct Version {
  int major_version;
  int minor_version;
  int patch_version;
};

Version version() noexcept;

// "major.minor.patch". The pointer is valid for the life of the program.
const char* version_string() noexcept;

}  // namespace fg
