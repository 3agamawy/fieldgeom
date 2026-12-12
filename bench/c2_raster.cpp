// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The large workload of docs/specs/C2.md on the float64 reference: a ball end in a holder over a
// shallow dome, in a raster of 500,000 cutter locations (marks 169 and 171).
//
//   fg_c2_raster [--passes n] [--places n] [--points n] [--threads n] [--no-check]
//                [--no-float32] [--many n]
//
// It prints how long the index takes to build and how large it is, then for a seeded sample of
// points how long one answer takes and how many entries were asked for it, from the swept solid
// and from the stock that was cut. An entry is one stage of the tool on one move.
//
// Then the same points through the float32 kernel, on the processor and on the GPU when there
// is one (marks 172 and 174): every answer against the reference, and the stock under a forced
// small limit of memory against the run without one.
//
// Then the check of mark 169, unless --no-check is given: for every point of the sample, every
// entry the index left out is asked by itself, with no index, no box and no order, and it is
// counted how many of them would have changed the answer. That is points times entries
// evaluations, on --threads threads. It takes long, and is run once for a report.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

#include "../tests/cut_support.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/eval/budget.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/gpu/sweep_engine.h"
#include "fieldgeom/graph/graph.h"
#include "fieldgeom/process/float32.h"
#include "fieldgeom/process/stock.h"
#include "fieldgeom/sweep/packed.h"
#include "fieldgeom/sweep/sweep.h"

// After the engine: windows.h gives short words another meaning.
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
// After windows.h
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

namespace {

using Clock = std::chrono::steady_clock;
using fg::Interval;
using fg::IVec3;
using fg::Vec3;
namespace sweep = fg::sweep;

double seconds_since(Clock::time_point start) {
  return std::chrono::duration<double>(Clock::now() - start).count();
}

double megabytes(std::uint64_t bytes) { return static_cast<double>(bytes) / (1024.0 * 1024.0); }

// The most memory this program has held at one time.
std::uint64_t most_memory() {
#if defined(_WIN32)
  PROCESS_MEMORY_COUNTERS counters{};
  if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters)) != 0) {
    return static_cast<std::uint64_t>(counters.PeakWorkingSetSize);
  }
  return 0;
#else
  rusage usage{};
  if (getrusage(RUSAGE_SELF, &usage) != 0) return 0;
#if defined(__APPLE__)
  return static_cast<std::uint64_t>(usage.ru_maxrss);
#else
  return static_cast<std::uint64_t>(usage.ru_maxrss) * 1024U;
#endif
#endif
}

// What the entries that the index left out say when each is asked by itself.
struct LeftOut {
  std::uint64_t entries = 0;  // left out, and asked here
  std::uint64_t nearer = 0;   // an upper end below the answer's
  std::uint64_t record = 0;   // the same upper end, and a lower move or stage
  std::uint64_t lower = 0;    // a lower end below the answer's
  std::uint64_t asked = 0;    // asked by the index
};

void ask_what_was_left_out(const sweep::Swept& swept, const Vec3& p, std::vector<char>& was_asked,
                           std::vector<sweep::Entry>& which, LeftOut& out) {
  const sweep::SweepMethod& method = sweep::linear_move_sweep();
  const std::size_t stages = swept.tool().stages.size();
  which.clear();
  swept.asked(p, &which);
  const sweep::SweptField f = swept.field(IVec3(p));
  was_asked.assign(swept.moves().size() * stages, 0);
  for (const sweep::Entry& e : which) was_asked[e.move * stages + e.stage] = 1;
  out.asked += which.size();
  for (std::size_t j = 0; j < swept.moves().size(); ++j) {
    const IVec3 q = IVec3(p) - IVec3(swept.moves()[j].from);
    for (std::size_t k = 0; k < stages; ++k) {
      if (was_asked[j * stages + k] != 0) continue;
      const Interval g = method.eval(swept.tool().stages[k], q, swept.spans()[j]).value;
      ++out.entries;
      out.nearer += g.hi() < f.value.hi() ? 1 : 0;
      out.record += g.hi() == f.value.hi() && (j < f.move || (j == f.move && k < f.stage)) ? 1 : 0;
      out.lower += g.lo() < f.value.lo() ? 1 : 0;
    }
  }
}

struct Options {
  fg::test::Dome dome;
  int points = 10000;
  int threads = 0;
  bool check = true;
  bool float32 = true;
  int many = 1000000;  // points of the run that times the GPU
};

bool parse(int argc, char** argv, Options& o) {
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    const auto number = [&](int& into) {
      if (i + 1 >= argc) return false;
      into = std::atoi(argv[++i]);
      return into > 0;
    };
    if (a == "--passes") {
      if (!number(o.dome.passes)) return false;
    } else if (a == "--places") {
      if (!number(o.dome.places)) return false;
    } else if (a == "--points") {
      if (!number(o.points)) return false;
    } else if (a == "--threads") {
      if (!number(o.threads)) return false;
    } else if (a == "--no-check") {
      o.check = false;
    } else if (a == "--no-float32") {
      o.float32 = false;
    } else if (a == "--many") {
      if (!number(o.many)) return false;
    } else {
      return false;
    }
  }
  return o.dome.passes >= 2 && o.dome.places >= 2;
}

// The sample: four points of five within 2 mm of the surface that was cut, one anywhere around
// the block, up into the holder.
std::vector<Vec3> sample(const fg::test::Dome& d, int count) {
  fg::test::Numbers rng(0x5eed0169);
  std::vector<Vec3> points;
  points.reserve(static_cast<std::size_t>(count));
  for (int i = 0; i < count; ++i) {
    const double x = rng.between(-2, d.block + 2);
    const double y = rng.between(-2, d.block + 2);
    const double z = i % 5 == 0 ? rng.between(-5, d.top + 40)
                                : fg::test::dome_height(d, x, y) + rng.between(-2.0, 2.0);
    points.push_back({x, y, z});
  }
  return points;
}

// The float32 kernel on the same points (marks 172 and 174 at full size): on the processor, and
// on the GPU when there is one. `fields` are the answers of the reference.
void float32_part(const fg::test::Dome& d, const sweep::Swept& swept,
                  const std::shared_ptr<const fg::compile::Program>& program,
                  const std::vector<Vec3>& points, const std::vector<sweep::SweptField>& fields,
                  int threads, int many) {
  using sweep::f32::Answer;
  using sweep::f32::Query;
  const Vec3 centre{0.5 * d.block, 0.5 * d.block, d.apex};
  const fg::Box3 block{{0.0, 0.0, 0.0}, {d.block, d.block, d.top}};
  std::string why;
  Clock::time_point start = Clock::now();
  const auto alone = sweep::Packed::make(swept, centre, nullptr, &why);
  const double pack = seconds_since(start);
  const auto cut = sweep::Packed::make(swept, centre, &block, &why);
  if (alone == nullptr || cut == nullptr) {
    std::printf("float32: the swept solid was refused: %s\n", why.c_str());
    return;
  }
  std::printf("float32: the lists made in %.3f s, %.1f MB\n", pack, megabytes(alone->bytes()));
  std::vector<Query> queries;
  queries.reserve(points.size());
  for (const Vec3& p : points) queries.push_back(sweep::query_of(p));
  const double n = static_cast<double>(points.size());

  // Every answer against the range of the reference at the same point.
  const auto against = [&](const std::vector<Answer>& said, const char* who, double seconds,
                           const char* of_what) {
    std::size_t outside = 0;
    std::size_t stronger = 0;
    std::size_t sure = 0;
    std::size_t other = 0;
    double widest = 0.0;
    double widest_near = 0.0;
    double farthest = 0.0;
    for (std::size_t i = 0; i < said.size(); ++i) {
      const Interval ref = fields[i].value;
      const double mid = 0.5 * said[i].lo + 0.5 * said[i].hi;
      const double rad = 0.5 * said[i].hi - 0.5 * said[i].lo;
      const double apart = std::fabs(mid - ref.mid());
      outside += apart <= rad + ref.rad() ? 0 : 1;
      farthest = std::max(farthest, apart);
      widest = std::max(widest, rad);
      if (std::fabs(ref.mid()) < 5.0) widest_near = std::max(widest_near, rad);
      sure += said[i].lo > 0.0F ? 1 : 0;
      stronger += said[i].lo > 0.0F && !(ref.lo() > 0.0) ? 1 : 0;
      other += said[i].move == fields[i].move && said[i].stage == fields[i].stage ? 0 : 1;
    }
    std::printf(
        "float32 %s: %zu points in %.3f s %s, %.1f us a point; outside its stated bound of "
        "the reference %zu, largest difference %.3e mm, widest stated bound %.3e mm (within "
        "5 mm of the tool %.3e mm); certainly outside %zu, of them not so by the reference "
        "%zu; another move or stage named %zu\n",
        who, said.size(), seconds, of_what, seconds / n * 1e6, outside, farthest, widest,
        widest_near, sure, stronger, other);
  };

  std::vector<Answer> said(queries.size());
  start = Clock::now();
  alone->answer(queries, said, false, static_cast<unsigned>(threads));
  const std::string on = "on " + std::to_string(threads) + " threads";
  against(said, "on the processor", seconds_since(start), on.c_str());

  start = Clock::now();
  const auto engine = fg::gpu::SweepEngine::create(*alone, why);
  if (engine == nullptr) {
    std::printf("GPU: not used: %s\n", why.c_str());
    return;
  }
  const double load = seconds_since(start);
  std::vector<Answer> card(queries.size());
  // Twice: the first run finds how many queries the GPU takes at a time.
  for (int run = 0; run < 2; ++run) {
    start = Clock::now();
    if (!engine->answer(queries, card, why)) {
      std::printf("GPU: it failed: %s\n", why.c_str());
      return;
    }
  }
  const double total = seconds_since(start);
  std::printf("GPU: the lists copied in %.3f s, %.1f MB on it; %.3f s with both copies\n", load,
              megabytes(engine->bytes()), total);
  against(card, "on the GPU", engine->seconds(), "on the GPU");

  // Many points at once: what the GPU answers in a second. Nothing here is compared: the
  // points above are.
  if (many > 0) {
    fg::test::Numbers rng(0x5eed0171);
    std::vector<Query> lots;
    lots.reserve(static_cast<std::size_t>(many));
    for (int i = 0; i < many; ++i) {
      const double x = rng.between(-2, d.block + 2);
      const double y = rng.between(-2, d.block + 2);
      const double z = i % 5 == 0 ? rng.between(-5, d.top + 40)
                                  : fg::test::dome_height(d, x, y) + rng.between(-2.0, 2.0);
      lots.push_back(sweep::query_of(Vec3{x, y, z}));
    }
    std::vector<Answer> out(lots.size());
    double best = 0.0;
    double with_copies = 0.0;
    for (int run = 0; run < 3; ++run) {
      start = Clock::now();
      if (!engine->answer(lots, out, why)) {
        std::printf("GPU: it failed: %s\n", why.c_str());
        return;
      }
      const double all = seconds_since(start);
      if (run == 0 || engine->seconds() < best) {
        best = engine->seconds();
        with_copies = all;
      }
    }
    std::printf(
        "GPU, many points: %d points in %.3f s on the GPU (%.3f s with both copies), %.2f us a "
        "point, %.0f points a second; the best of 3 runs\n",
        many, best, with_copies, best / many * 1e6, many / best);
  }

  // Mark 174: the stock that was cut, under a forced small limit of memory.
  const auto as_evaluator = [](fg::gpu::SweepEngine& e) {
    return fg::process::make_float32_evaluator([&e](std::span<const Query> q, std::span<Answer> out,
                                                    std::string& w) { return e.answer(q, out, w); },
                                               true);
  };
  const auto whole_engine = fg::gpu::SweepEngine::create(*cut, why);
  if (whole_engine == nullptr || program == nullptr) {
    std::printf("GPU: the stock was not asked: %s\n", why.c_str());
    return;
  }
  const auto reference = fg::eval::make_reference_evaluator(program);
  const fg::eval::Cost cost{whole_engine->bytes(), fg::gpu::SweepEngine::kBytesAQuery};
  const auto fast = as_evaluator(*whole_engine);
  const fg::eval::Budgeted whole =
      fg::eval::evaluate_within(fast.get(), cost, *reference, points, {}, {});
  fg::eval::Limits limits;
  const std::size_t tile = std::max<std::size_t>(1, points.size() / 16);
  limits.memory = cost.fixed + cost.per_point * tile;
  const auto small_engine = fg::gpu::SweepEngine::create(*cut, why, 0, limits.memory);
  if (small_engine == nullptr) {
    std::printf("GPU: no engine within %llu bytes: %s\n",
                static_cast<unsigned long long>(limits.memory), why.c_str());
    return;
  }
  const auto held = as_evaluator(*small_engine);
  const fg::eval::Budgeted tiled =
      fg::eval::evaluate_within(held.get(), cost, *reference, points, {}, limits);
  std::size_t differ = 0;
  for (std::size_t i = 0; i < points.size(); ++i) {
    const fg::eval::Sample& a = tiled.samples[i];
    const fg::eval::Sample& b = whole.samples[i];
    differ += std::memcmp(&a.value, &b.value, 8) == 0 &&
                      std::memcmp(&a.error_bound, &b.error_bound, 8) == 0 && a.status == b.status
                  ? 0
                  : 1;
  }
  std::printf(
      "GPU, the stock under a limit: the lists take %llu bytes and a query %llu; without a "
      "limit %llu tile, %llu points from the GPU, %llu from the reference; under %llu bytes "
      "%llu tiles of %llu points, at most %llu bytes, %llu points from the GPU, %llu from the "
      "reference, faults %zu; answers that differ between the two runs %zu\n",
      static_cast<unsigned long long>(cost.fixed), static_cast<unsigned long long>(cost.per_point),
      static_cast<unsigned long long>(whole.tiles), static_cast<unsigned long long>(whole.fast),
      static_cast<unsigned long long>(whole.reference),
      static_cast<unsigned long long>(limits.memory), static_cast<unsigned long long>(tiled.tiles),
      static_cast<unsigned long long>(tiled.tile_points),
      static_cast<unsigned long long>(tiled.peak), static_cast<unsigned long long>(tiled.fast),
      static_cast<unsigned long long>(tiled.reference), tiled.faults.size() + whole.faults.size(),
      differ);
}

}  // namespace

int main(int argc, char** argv) {
  Options o;
  if (!parse(argc, argv, o)) {
    std::fputs(
        "usage: fg_c2_raster [--passes n] [--places n] [--points n] [--threads n] [--no-check] "
        "[--no-float32] [--many n]\n",
        stderr);
    return 2;
  }
  if (o.threads <= 0) {
    o.threads = static_cast<int>(std::max(1U, std::thread::hardware_concurrency()));
  }
  const fg::test::Dome& d = o.dome;

  // The moves and the index.
  std::vector<sweep::Move> moves = fg::test::dome_moves(d);
  const std::size_t locations = moves.size() + 1;
  Clock::time_point start = Clock::now();
  const auto swept = sweep::Swept::make(fg::test::dome_tool(d), moves);
  const double build = seconds_since(start);
  if (swept == nullptr) {
    std::fputs("the swept solid was refused\n", stderr);
    return 1;
  }
  const sweep::IndexStats stats = swept->index().stats();
  std::printf("workload: %zu cutter locations, %zu moves, %zu stages, %zu entries\n", locations,
              swept->moves().size(), swept->tool().stages.size(), stats.entries);
  std::printf(
      "index: built with the swept solid in %.3f s; %zu nodes, %zu leaves, %zu deep, %.1f MB\n",
      build, stats.nodes, stats.leaves, stats.depth, megabytes(stats.bytes));

  // One answer from the swept solid.
  const std::vector<Vec3> points = sample(d, o.points);
  double sum = 0.0;
  std::vector<sweep::SweptField> fields;
  fields.reserve(points.size());
  start = Clock::now();
  for (const Vec3& p : points) fields.push_back(swept->field(IVec3(p)));
  const double field = seconds_since(start);
  for (const sweep::SweptField& f : fields) sum += f.value.hi();
  std::uint64_t asked = 0;
  std::uint64_t boxes = 0;
  std::uint64_t most = 0;
  std::uint64_t asked_near = 0;
  std::uint64_t asked_far = 0;
  for (std::size_t i = 0; i < points.size(); ++i) {
    const sweep::Asked a = swept->asked(points[i]);
    asked += a.entries;
    boxes += a.boxes;
    most = std::max(most, a.entries);
    (i % 5 == 0 ? asked_far : asked_near) += a.entries;
  }
  const double n = static_cast<double>(points.size());
  const double anywhere = static_cast<double>((points.size() + 4) / 5);
  std::printf(
      "swept solid: %zu points, %.1f us a point; %.1f entries asked for a point (%.4f%% of "
      "them), most %llu; %.1f near the surface, %.1f anywhere; %.1f boxes looked at; %.3f us "
      "an entry asked\n",
      points.size(), field / n * 1e6, static_cast<double>(asked) / n,
      100.0 * static_cast<double>(asked) / (n * static_cast<double>(stats.entries)),
      static_cast<unsigned long long>(most), static_cast<double>(asked_near) / (n - anywhere),
      static_cast<double>(asked_far) / anywhere, static_cast<double>(boxes) / n,
      field / static_cast<double>(asked) * 1e6);

  // One answer from the stock that was cut: value, bound, gradient, record and status.
  std::shared_ptr<const fg::compile::Program> program;
  {
    fg::graph::Graph g;
    fg::process::Stock stock(g, fg::test::dome_block(g, d));
    std::string why;
    start = Clock::now();
    if (!stock.cut(fg::test::dome_tool(d), std::move(moves), &why)) {
      std::fprintf(stderr, "the cut was refused: %s\n", why.c_str());
      return 1;
    }
    const fg::compile::Compiled compiled = stock.program();
    const double cut = seconds_since(start);
    if (compiled.program == nullptr) {
      std::fputs("the stock has no field\n", stderr);
      return 1;
    }
    program = compiled.program;
    std::size_t certified = 0;
    double widest = 0.0;
    start = Clock::now();
    for (const Vec3& p : points) {
      const fg::eval::Sample s = fg::eval::evaluate(*compiled.program, p).sample;
      if (s.status == fg::eval::Status::Certified) {
        ++certified;
        widest = std::max(widest, s.error_bound);
      }
      sum += s.value;
    }
    const double eval = seconds_since(start);
    std::printf(
        "stock: cut and compiled in %.3f s; %.1f us a point; %zu of %zu points certified, "
        "widest bound of them %.3e mm\n",
        cut, eval / n * 1e6, certified, points.size(), widest);
  }
  std::printf("most memory so far: %.1f MB\n", megabytes(most_memory()));
  std::fflush(stdout);

  if (o.float32) {
    float32_part(d, *swept, program, points, fields, o.threads, o.many);
    std::printf("most memory so far: %.1f MB\n", megabytes(most_memory()));
    std::fflush(stdout);
  }

  // Mark 169: every entry that was left out, asked by itself.
  if (o.check) {
    const std::size_t entries = stats.entries;
    std::vector<LeftOut> parts(static_cast<std::size_t>(o.threads));
    std::atomic<std::size_t> next{0};
    start = Clock::now();
    std::vector<std::thread> workers;
    for (int t = 0; t < o.threads; ++t) {
      workers.emplace_back([&, t] {
        std::vector<char> was_asked;
        std::vector<sweep::Entry> which;
        for (;;) {
          const std::size_t i = next.fetch_add(1);
          if (i >= points.size()) break;
          ask_what_was_left_out(*swept, points[i], was_asked, which,
                                parts[static_cast<std::size_t>(t)]);
        }
      });
    }
    for (std::thread& w : workers) w.join();
    const double check = seconds_since(start);
    LeftOut out;
    for (const LeftOut& part : parts) {
      out.entries += part.entries;
      out.nearer += part.nearer;
      out.record += part.record;
      out.lower += part.lower;
      out.asked += part.asked;
    }
    const bool all = out.entries + out.asked == entries * points.size();
    std::printf(
        "no false cull: %zu points, %llu entries left out, each asked by itself (%.0f s on %d "
        "threads, %.3f us each): nearer than the answer %llu, would be named in its place %llu, "
        "a lower end below the answer's %llu; every entry of every point accounted for: %s\n",
        points.size(), static_cast<unsigned long long>(out.entries), check, o.threads,
        check * o.threads / static_cast<double>(std::max<std::uint64_t>(1, out.entries)) * 1e6,
        static_cast<unsigned long long>(out.nearer), static_cast<unsigned long long>(out.record),
        static_cast<unsigned long long>(out.lower), all ? "yes" : "NO");
    std::printf("most memory: %.1f MB\n", megabytes(most_memory()));
    if (!all || out.nearer != 0 || out.record != 0 || out.lower != 0) return 1;
  }
  // The sum keeps the timed loops from being dropped.
  return sum == sum ? 0 : 1;
}
