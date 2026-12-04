// Real STEP files. Everything under samples/ is read, whatever it is. The folder is never
// committed (docs/DECISIONS.md, P9), so these tests skip themselves when it holds no STEP file.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

#include <gtest/gtest.h>

#include "fieldgeom/core/diagnostic.h"
#include "fieldgeom/core/job.h"
#include "fieldgeom/io/source.h"
#include "fieldgeom/step/part21.h"

namespace {

namespace fs = std::filesystem;

std::vector<fs::path> sample_files() {
  std::vector<fs::path> files;
  std::error_code ec;
  const fs::path root = FG_SAMPLES_DIR;
  if (!fs::is_directory(root, ec)) return files;
  for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    if (!it->is_regular_file(ec)) continue;
    std::string ext = it->path().extension().string();
    for (char& c : ext) c = (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
    if (ext == ".stp" || ext == ".step" || ext == ".p21") files.push_back(it->path());
  }
  std::sort(files.begin(), files.end());
  return files;
}

TEST(RealFiles, ExchangeFileLayer) {
  const auto files = sample_files();
  if (files.empty()) GTEST_SKIP() << "no STEP files under samples/";
  for (const fs::path& path : files) {
    SCOPED_TRACE(path.string());
    fg::io::FileSource source(path.string());
    ASSERT_TRUE(source.ok());
    std::string bytes;
    ASSERT_TRUE(fg::io::read_all(source, 1ull << 31, bytes));
    fg::Diagnostics diags;
    const auto t0 = std::chrono::steady_clock::now();
    const auto file = fg::step::parse_exchange_file(bytes, diags, fg::null_job_context());
    const double seconds =
        std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::string codes;
    for (const auto& c : diags.by_code()) {
      codes += " " + c.code + "=" + std::to_string(c.total);
    }
    std::printf("[ measured ] %-44s %8.2f MB %8zu instances %6.3f s%s\n",
                std::string(fg::io::base_name(source.name())).c_str(),
                static_cast<double>(bytes.size()) / 1e6, file.instances.size(), seconds,
                codes.c_str());
    EXPECT_TRUE(file.is_step);
    EXPECT_TRUE(file.complete);
    // These files come from released CAD systems: the text layer must take all of them whole.
    EXPECT_EQ(diags.count("step.syntax"), 0u);
    EXPECT_EQ(diags.count("step.truncated"), 0u);
    EXPECT_EQ(diags.count("step.duplicate_id"), 0u);
    for (const auto& d : diags.items()) {
      if (d.severity != fg::Severity::Info) {
        std::printf("             %s line %u: %s\n", d.code.c_str(), d.line, d.message.c_str());
      }
    }
  }
}

}  // namespace
