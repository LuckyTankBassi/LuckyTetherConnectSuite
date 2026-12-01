// SwiftPM requires every C target to have at least one source file, otherwise it refuses to build.
//
// The entire content of this target is really include/luckytetherconnectsuite_c.h (a symbolic link to the C++ side's
// header) -- the real implementation is in libluckytetherconnectsuite.dylib. This empty translation unit only serves to
// satisfy SwiftPM's formal requirement.
//
// Incidentally it does one useful thing: it wraps the header once, so that "syntax that only C++ understands was written into the header"
// and similar problems are found at compile time, without waiting for the import on the Swift side to fail.
#include "luckytetherconnectsuite_c.h"

// A non-exported dummy symbol, to keep some linkers from warning about a completely empty object file.
static const int luckytetherconnectsuite_c_shim_anchor = 0;
const int* luckytetherconnectsuite_c_shim_unused(void);
const int* luckytetherconnectsuite_c_shim_unused(void) { return &luckytetherconnectsuite_c_shim_anchor; }
