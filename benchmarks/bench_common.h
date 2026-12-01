// Registration entry point of the infrastructure-layer microbenchmarks.
#pragma once

namespace luckytetherconnectsuite::bench {

class Runner;

/// Registers all of tk_common's microbenchmarks with the runner.
void RegisterCommonBenchmarks(Runner& runner);

}  // namespace luckytetherconnectsuite::bench
