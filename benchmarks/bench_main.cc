// Performance benchmark entry point.
//
// The output is a complete Markdown document (on standard output), which can be redirected directly into
// docs/BENCHMARKS.md:
//
//   ./build-rel/bin/luckytetherconnectsuite_bench > docs/BENCHMARKS.md
//
// Progress information goes to standard error and does not pollute the report.
#include <cstdio>
#include <string>
#include <vector>

#include "bench_common.h"
#include "bench_net.h"
#include "bench_rndis.h"
#include "harness.h"
#include "luckytetherconnectsuite/common/scheduling.h"
#include "luckytetherconnectsuite/version.h"

int main() {
  // The benchmark thread itself also runs with the data path's QoS, otherwise it might be scheduled onto efficiency cores,
  // and the measured numbers would be worse than at actual runtime.
  luckytetherconnectsuite::ConfigureCurrentThread("bench", luckytetherconnectsuite::ThreadRole::kDataPath);

  const std::string version{luckytetherconnectsuite::GetVersionString()};
  std::printf("# LuckyTetherConnectSuite 性能基准\n\n");
  std::printf("由 `luckytetherconnectsuite_bench` 自动生成 —— %s\n\n", version.c_str());
  std::printf("> 重新生成：`./build-rel/bin/luckytetherconnectsuite_bench > docs/BENCHMARKS.md`\n");
  std::printf("> 必须使用 **未启用消毒器的 Release 构建**，否则数字无参考价值。\n\n");

  luckytetherconnectsuite::bench::PrintEnvironment();

  std::fprintf(stderr, "开始测量……\n");

  {
    luckytetherconnectsuite::bench::Runner runner;
    luckytetherconnectsuite::bench::RegisterCommonBenchmarks(runner);
    luckytetherconnectsuite::bench::PrintMarkdownReport(runner.RunAll(), "基础设施层（tk_common）");
  }
  {
    luckytetherconnectsuite::bench::Runner runner;
    luckytetherconnectsuite::bench::RegisterRndisBenchmarks(runner);
    luckytetherconnectsuite::bench::PrintMarkdownReport(runner.RunAll(), "RNDIS 编解码（tk_rndis）");
  }
  {
    // The link layer needs root. When skipped, a trace must also be left in the report -- otherwise the reader cannot tell whether this report
    // means "tested and fine" or "not tested at all".
    luckytetherconnectsuite::bench::Runner runner;
    std::string skip_reason;
    if (luckytetherconnectsuite::bench::RegisterNetBenchmarks(runner, skip_reason)) {
      luckytetherconnectsuite::bench::PrintMarkdownReport(runner.RunAll(), "feth / BPF 链路层（tk_net，需 root）");
      // It must be torn down here and cannot be left to static destruction -- see bench_net.h for the reason.
      luckytetherconnectsuite::bench::ShutdownNetBenchmarks();
    } else {
      std::printf("## feth / BPF 链路层（tk_net，需 root）\n\n");
      std::printf("**本次未测量** —— %s。\n\n", skip_reason.c_str());
      std::printf("补测方法：`sudo ./build/bin/luckytetherconnectsuite_bench > docs/BENCHMARKS.md`\n\n");
      std::fprintf(stderr, "  跳过链路层基准：%s\n", skip_reason.c_str());
    }
  }

  std::fprintf(stderr, "测量完成。\n");
  return 0;
}
