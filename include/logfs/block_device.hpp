#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace logfs {

/// Index of a fixed-size block within a BlockDevice.
using BlockId = std::uint64_t;

/// Fixed-size, block-addressed storage abstraction.
///
/// Every persistent byte read or written by LogFS goes through this
/// interface. Implementations target only in-memory images or regular host
/// files and run as an ordinary user; raw devices are deliberately out of
/// scope.
///
/// A write replaces one whole block. The interface itself promises no
/// atomicity or ordering: a failed write may leave the block partially
/// updated (torn), and completed writes are not guaranteed durable until
/// flush() returns. Crash-consistency tests rely on being able to observe
/// exactly these states.
///
/// Error handling:
///   - std::invalid_argument if a supplied buffer is not exactly block_size()
///   - std::out_of_range    if block >= block_count()
///   - std::system_error    for I/O failures reported by the backend
///
/// Thread safety: individual implementations may document stronger
/// guarantees, but callers must not assume concurrent access is safe.
class BlockDevice {
public:
    /// Size of one block in bytes. Always greater than zero and constant for
    /// the lifetime of the device.
    [[nodiscard]] virtual std::size_t block_size() const noexcept = 0;

    /// Number of addressable blocks. Valid ids are [0, block_count()).
    [[nodiscard]] virtual std::uint64_t block_count() const noexcept = 0;

    /// Reads block `block` into `dst`.
    ///
    /// Throws std::invalid_argument if dst.size() != block_size(),
    /// std::out_of_range if block >= block_count(), or std::system_error on
    /// I/O failure. On failure, dst may have been partially overwritten.
    virtual void read(BlockId block, std::span<std::byte> dst) const = 0;

    /// Writes `src` into block `block`, replacing its previous contents.
    ///
    /// Throws std::invalid_argument if src.size() != block_size(),
    /// std::out_of_range if block >= block_count(), or std::system_error on
    /// I/O failure. After a failure the block contents are unspecified and
    /// may be torn.
    virtual void write(BlockId block, std::span<const std::byte> src) = 0;

    /// Makes every completed write issued before this call durable.
    ///
    /// Writes issued before a successful flush() must be durable before any
    /// write issued after it becomes durable. Calling flush() with no pending
    /// writes is valid and has no effect. Throws std::system_error on I/O
    /// failure, after which durability guarantees are unspecified.
    virtual void flush() = 0;

    /// Destroys the device. Pending unflushed writes may be lost.
    virtual ~BlockDevice();

    BlockDevice(const BlockDevice&) = delete;
    BlockDevice& operator=(const BlockDevice&) = delete;
    BlockDevice(BlockDevice&&) = delete;
    BlockDevice& operator=(BlockDevice&&) = delete;

protected:
    /// Only derived classes (and their factories) may construct a device.
    BlockDevice() = default;
};

}  // namespace logfs
