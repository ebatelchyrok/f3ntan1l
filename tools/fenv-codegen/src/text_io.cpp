#include "fentanyl/codegen/text_io.hpp"

#include <fstream>
#include <ios>
#include <system_error>

#include "fentanyl/codegen/utf8.hpp"

namespace fentanyl::codegen {

bool PathIsFile(const fs::path &path) noexcept {
  std::error_code error;
  return fs::is_regular_file(path, error) && !error;
}

bool PathIsDirectory(const fs::path &path) noexcept {
  std::error_code error;
  return fs::is_directory(path, error) && !error;
}

bool ReadFileBytes(const fs::path &path, std::string &out, std::string &error) {
  std::ifstream stream(path, std::ios::binary);
  if (!stream) {
    error = "cannot open " + PathForLog(path);
    return false;
  }
  std::string bytes;
  char buffer[1 << 15];
  while (stream) {
    stream.read(buffer, sizeof(buffer));
    bytes.append(buffer, static_cast<std::size_t>(stream.gcount()));
  }
  if (stream.bad()) {
    error = "read failure in " + PathForLog(path);
    return false;
  }
  out = std::move(bytes);
  return true;
}

bool ReadTextFileUtf8(const fs::path &path, std::string &out,
                      std::string &error) {
  std::string bytes;
  if (!ReadFileBytes(path, bytes, error)) {
    return false;
  }
  out = SanitizeUtf8(bytes);
  return true;
}

bool WriteFileBytes(const fs::path &path, std::string_view bytes,
                    std::string &error) {
  std::error_code fs_error;
  const fs::path parent = path.parent_path();
  if (!parent.empty()) {
    fs::create_directories(parent, fs_error);
    if (fs_error) {
      error = "cannot create " + PathForLog(parent) + ": " + fs_error.message();
      return false;
    }
  }
  std::ofstream stream(path, std::ios::binary | std::ios::trunc);
  if (!stream) {
    error = "cannot write " + PathForLog(path);
    return false;
  }
  stream.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
  if (!stream) {
    error = "write failure in " + PathForLog(path);
    return false;
  }
  return true;
}

std::string PathForLog(const fs::path &path) { return path.string(); }

std::string NormalizeNewlines(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (std::size_t i = 0; i < text.size(); ++i) {
    if (text[i] == '\r') {
      if (i + 1 < text.size() && text[i + 1] == '\n') {
        ++i;
      }
      out.push_back('\n');
      continue;
    }
    out.push_back(text[i]);
  }
  return out;
}

} // namespace fentanyl::codegen
