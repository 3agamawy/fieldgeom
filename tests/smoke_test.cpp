// M0 smoke test: the library links and reports the version set in CMake.
#include <string>

#include <gtest/gtest.h>

#include "fieldgeom/version.h"

TEST(Smoke, VersionMatchesBuild) {
  const fg::Version v = fg::version();
  EXPECT_EQ(v.major_version, FG_EXPECTED_VERSION_MAJOR);
  EXPECT_EQ(v.minor_version, FG_EXPECTED_VERSION_MINOR);
  EXPECT_EQ(v.patch_version, FG_EXPECTED_VERSION_PATCH);
  EXPECT_EQ(std::string(fg::version_string()), FG_EXPECTED_VERSION_STRING);
}
