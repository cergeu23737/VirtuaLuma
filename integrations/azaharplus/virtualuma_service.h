#pragma once

namespace Core {
class System;
}

namespace VirtuaLuma {

// Installs the guest-visible vlu:U IPC service into the current emulated system.
// Call once after Service::Init() has created the ServiceManager.
void Install(Core::System& system);

} // namespace VirtuaLuma
