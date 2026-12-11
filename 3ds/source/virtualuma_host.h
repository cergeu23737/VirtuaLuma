#pragma once

#include <3ds.h>

#ifdef __cplusplus
extern "C" {
#endif

// Returns 0 when the emulator-side VirtuaLuma bridge responds correctly.
// protocol_version is encoded as major<<16 | minor<<8 | patch.
Result virtualuma_host_probe(u32* protocol_version, u32* capabilities);

#ifdef __cplusplus
}
#endif
