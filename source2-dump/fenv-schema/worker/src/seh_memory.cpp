/**
 * fenv-schema worker — SEH-protected memory reads (implementation)
 *
 * Every function here is deliberately tiny and free of unwindable objects so
 * MSVC accepts `__try` alongside `/EHsc` (C2712 would otherwise fire).
 */
#include "seh_memory.hpp"

#include <cstring>

namespace fenv::worker {

bool ReadPtr(std::uintptr_t address, std::uintptr_t &out) {
  __try {
    out = *reinterpret_cast<const std::uintptr_t *>(address);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadI8(std::uintptr_t address, std::int8_t &out) {
  __try {
    out = *reinterpret_cast<const std::int8_t *>(address);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadI16(std::uintptr_t address, std::int16_t &out) {
  __try {
    out = *reinterpret_cast<const std::int16_t *>(address);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadI32(std::uintptr_t address, std::int32_t &out) {
  __try {
    out = *reinterpret_cast<const std::int32_t *>(address);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadU32(std::uintptr_t address, std::uint32_t &out) {
  __try {
    out = *reinterpret_cast<const std::uint32_t *>(address);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadI64(std::uintptr_t address, std::int64_t &out) {
  __try {
    out = *reinterpret_cast<const std::int64_t *>(address);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadBytes(std::uintptr_t address, void *out, std::size_t length) {
  __try {
    std::memcpy(out, reinterpret_cast<const void *>(address), length);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

// Reads bytes into a caller buffer with a hard length limit; used by the string
// validators. Kept object-free for the same reason as the primitives above.
static bool ReadPrintableString(std::uintptr_t address, const char *&out,
                                bool allow_empty) {
  __try {
    const char *text = reinterpret_cast<const char *>(address);
    if (text == nullptr)
      return false;
    int length = 0;
    for (int i = 0; i < 128; ++i) {
      const char c = text[i];
      if (c == '\0')
        break;
      if (c < 0x20 || c > 0x7E)
        return false;
      ++length;
    }
    if (length == 0 && !allow_empty)
      return false;
    out = text;
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool ReadString(std::uintptr_t address, const char *&out) {
  return ReadPrintableString(address, out, /*allow_empty=*/false);
}

bool ReadStringCopy(std::uintptr_t address, char *buffer,
                    std::size_t capacity) {
  if (buffer == nullptr || capacity == 0)
    return false;
  buffer[0] = '\0';
  __try {
    const char *text = reinterpret_cast<const char *>(address);
    if (text == nullptr)
      return false;
    std::size_t index = 0;
    for (; index + 1 < capacity && index < 128; ++index) {
      const char c = text[index];
      if (c == '\0') {
        buffer[index] = '\0';
        return index > 0;
      }
      if (c < 0x20 || c > 0x7E) {
        buffer[0] = '\0';
        return false;
      }
      buffer[index] = c;
    }
    buffer[index] = '\0';
    return index > 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    buffer[0] = '\0';
    return false;
  }
}

} // namespace fenv::worker
