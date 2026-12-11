---
source_file: "bench/census.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# census.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/census.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/census.cpp) · 137 lines

Recent commits:

- 2026-12-09 · `12e58a19c` · bench: fg_census loads many files through one engine

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Loads many files through one engine and says, file by file, how long each took, how many solids
// and faces it has and which solids pass through themselves, then what kinds of entity appear in
// all of them and what became of them (plans/P6.md, items 4 to 6). For public files: it prints
// their paths.
//
//   fg_census [--overlap-check all|freeform] [--threads n] [--list file] <file> ...
```

> [!abstract]- Full source (137 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Loads many files through one engine and says, file by file, how long each took, how many solids
> // and faces it has and which solids pass through themselves, then what kinds of entity appear in
> // all of them and what became of them (plans/P6.md, items 4 to 6). For public files: it prints
> // their paths.
> //
> //   fg_census [--overlap-check all|freeform] [--threads n] [--list file] <file> ...
> #include <algorithm>
> #include <chrono>
> #include <cstdio>
> #include <cstdlib>
> #include <fstream>
> #include <map>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/face_set.h"
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> struct Kind {
>   std::string treatment;
>   std::uint64_t files = 0, count = 0, used = 0, ignored = 0, reported = 0;
> };
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   fg::api::EngineConfig config;
>   const unsigned all = std::max(1U, std::thread::hardware_concurrency());
>   config.threads = std::min(8U, all > 4 ? all - 4 : 1U);
>   std::vector<std::string> files;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     if (arg == "--overlap-check" && i + 1 < argc) {
>       const std::string way = argv[++i];
>       if (way != "all" && way != "freeform") {
>         std::fputs("--overlap-check takes all or freeform\n", stderr);
>         return 1;
>       }
>       config.overlap_check =
>           way == "all" ? fg::brep::OverlapCheck::All : fg::brep::OverlapCheck::Freeform;
>     } else if (arg == "--threads" && i + 1 < argc) {
>       config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
>     } else if (arg == "--list" && i + 1 < argc) {
>       std::ifstream in(argv[++i]);
>       for (std::string line; std::getline(in, line);) {
>         if (!line.empty() && line.back() == '\r') line.pop_back();
>         if (!line.empty()) files.push_back(line);
>       }
>     } else if (!arg.empty() && arg[0] == '-') {
>       std::fputs(
>           "fg_census [--overlap-check all|freeform] [--threads n] [--list file] <file> ...\n",
>           stderr);
>       return 1;
>     } else {
>       files.push_back(arg);
>     }
>   }
>   const auto engine = fg::api::Engine::create(config);
>   std::map<std::string, Kind> kinds;
>   std::map<std::string, std::uint64_t> codes;  // files with each diagnostic code
>   int failed = 0;
>   for (std::size_t k = 0; k < files.size(); ++k) {
>     const Clock::time_point start = Clock::now();
>     const auto load = engine->load_file(files[k]);
>     const fg::api::JobState state = load->wait();
>     const double seconds = since(start);
>     if (state != fg::api::JobState::Succeeded) {
>       std::printf("file %zu | %s | failed | %.3f s | %s\n", k + 1, files[k].c_str(), seconds,
>                   load->failure().c_str());
>       ++failed;
>       continue;
>     }
>     const auto scene = load->scene();
>     std::size_t faces = 0;
>     std::size_t crossing = 0;
>     std::size_t freeform = 0;
>     for (const fg::api::SceneSolid& s : scene->solids) {
>       faces += s.set->info().faces;
>       crossing += s.set->info().crossing ? 1 : 0;
>       freeform += s.set->info().freeform != 0 ? 1 : 0;
>     }
>     std::map<std::string, int> here;
>     for (const fg::Diagnostic& d : scene->diagnostics.items()) {
>       here[d.code] += 1;
>       // Where the surface was found to pass through itself, to be checked (plans/P6.md, item 4).
>       if (d.code == "face_set.crossing") {
>         std::printf("crossing | file %zu | %s\n", k + 1, d.message.c_str());
>       }
>     }
>     for (const fg::Diagnostic& d : scene->import.diagnostics.items()) here[d.code] += 1;
>     std::string list;
>     for (const auto& [code, n] : here) {
>       codes[code] += 1;
>       list += " " + code + "=" + std::to_string(n);
>     }
>     for (const fg::io::CensusEntry& e : scene->import.census) {
>       Kind& kind = kinds[e.type];
>       kind.treatment = fg::io::to_string(e.treatment);
>       kind.files += 1;
>       kind.count += e.count;
>       kind.used += e.used;
>       kind.ignored += e.ignored;
>       kind.reported += e.reported;
>     }
>     std::printf(
>         "file %zu | %s | loaded | %.3f s | solids %zu | with freeform %zu | crossing %zu | faces "
>         "%zu | field %s |%s\n",
>         k + 1, files[k].c_str(), seconds, scene->solids.size(), freeform, crossing, faces,
>         scene->program != nullptr ? "yes" : "no", list.c_str());
>     std::fflush(stdout);
>   }
>   for (const auto& [type, kind] : kinds) {
>     std::printf(
>         "kind | %s | %s | files %llu | count %llu | used %llu | ignored %llu | reported %llu\n",
>         type.c_str(), kind.treatment.c_str(), static_cast<unsigned long long>(kind.files),
>         static_cast<unsigned long long>(kind.count), static_cast<unsigned long long>(kind.used),
>         static_cast<unsigned long long>(kind.ignored),
>         static_cast<unsigned long long>(kind.reported));
>   }
>   for (const auto& [code, n] : codes) {
>     std::printf("code | %s | files %llu\n", code.c_str(), static_cast<unsigned long long>(n));
>   }
>   std::printf("files %zu, failed %d\n", files.size(), failed);
>   return 0;
> }
> ```
<!-- context:end -->

## Connections
- [[Clock_3]] - `contains` [EXTRACTED]
- [[Kind]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[main()_8]] - `contains` [EXTRACTED]
- [[map_15]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[since()_4]] - `contains` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294