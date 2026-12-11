#pragma once

#include <3ds.h>

#ifdef __cplusplus
extern "C" {
#endif

// Returns 0 when the emulator-side VirtuaLuma bridge responds correctly.
// protocol_version is encoded as major<<16 | minor<<8 | patch.
// plugin_loader_flags: bit 0 available, bit 1 enabled, bit 2 allows game changes,
// bit 3 a plugin is currently loaded.
Result virtualuma_host_probe(u32* protocol_version, u32* capabilities,
                             u32* plugin_loader_flags);

#ifdef __cplusplus
}
#endif
