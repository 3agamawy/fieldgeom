#include "fieldgeom/version.h"

namespace fg {

Version version() noexcept { return Version{FG_VERSION_MAJOR, FG_VERSION_MINOR, FG_VERSION_PATCH}; }

const char* version_string() noexcept { return FG_VERSION_STRING; }

}  // namespace fg
