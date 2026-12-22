#include "logfs/block_device.hpp"

namespace logfs {

// Out-of-line key function: anchors the vtable and makes the library target
// compile the public header on every build.
BlockDevice::~BlockDevice() = default;

}  // namespace logfs
