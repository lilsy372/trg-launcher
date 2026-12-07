#include "package.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <vector>

#include "stfs_package.h"
#include <trg/updater.h>

namespace trg::hub {
namespace fs = std::filesystem;

namespace {

uint32_t Be32(const uint8_t* p) { return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3]; }

std::string Lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
  return s;
}

std::string Utf8(const fs::path& p) {
  auto s = p.generic_u8string();
  return std::string(s.begin(), s.end());
}

constexpr uint32_t kContentTypeArcade = 0x000D0000;

}  // namespace

uint32_t ReadPackageTitleId(const std::string& utf8_file) {
  std::ifstream f(fs::u8path(utf8_file), std::ios::binary);
  std::array<uint8_t, 0x400> h{};
  if (!f.read(reinterpret_cast<char*>(h.data()), h.size())) return 0;
  const bool magic = (h[0] == 'L' && h[1] == 'I' && h[2] == 'V' && h[3] == 'E') ||
                     (h[0] == 'P' && h[1] == 'I' && h[2] == 'R' && h[3] == 'S') ||
                     (h[0] == 'C' && h[1] == 'O' && h[2] == 'N' && h[3] == ' ');
  if (!magic || Be32(&h[0x344]) != kContentTypeArcade) return 0;
  return Be32(&h[0x360]);
}

uint32_t ReadXexTitleId(const std::string& utf8_xex) {
  XexExecutionInfo info;
  return ReadXexExecutionInfo(utf8_xex, &info) ? info.title_id : 0;
}

bool ReadXexExecutionInfo(const std::string& utf8_xex, XexExecutionInfo* info) {
  if (!info) return false;
  std::ifstream f(fs::u8path(utf8_xex), std::ios::binary);
  if (!f) return false;

  f.seekg(0, std::ios::end);
  const std::streamoff file_size = f.tellg();
  if (file_size < 0x18) return false;

  std::array<uint8_t, 0x18> header{};
  f.seekg(0, std::ios::beg);
  if (!f.read(reinterpret_cast<char*>(header.data()), std::streamsize(header.size())) ||
      header[0] != 'X' || header[1] != 'E' || header[2] != 'X' || header[3] != '2') {
    return false;
  }

  const uint32_t count = Be32(&header[0x14]);
  const uint64_t table_end = 0x18ull + uint64_t(count) * 8;
  if (table_end > uint64_t(file_size)) return false;

  std::array<uint8_t, 8> entry{};
  std::array<uint8_t, 0x18> execution_info{};
  for (uint32_t i = 0; i < count; ++i) {
    f.seekg(std::streamoff(0x18ull + uint64_t(i) * 8), std::ios::beg);
    if (!f.read(reinterpret_cast<char*>(entry.data()), std::streamsize(entry.size()))) return false;
    if (Be32(entry.data()) != 0x00040006) continue;

    const uint32_t offset = Be32(&entry[4]);
    if (uint64_t(offset) + execution_info.size() > uint64_t(file_size)) return false;
    f.seekg(std::streamoff(offset), std::ios::beg);
    if (!f.read(reinterpret_cast<char*>(execution_info.data()), std::streamsize(execution_info.size())))
      return false;

    info->media_id = Be32(&execution_info[0]);
    info->version = Be32(&execution_info[4]);
    info->base_version = Be32(&execution_info[8]);
    info->title_id = Be32(&execution_info[12]);
    return true;
  }
  return false;
}

std::string XexVersionString(uint32_t value) {
  return std::to_string((value >> 28) & 0xF) + "." + std::to_string((value >> 24) & 0xF) + "." +
         std::to_string((value >> 8) & 0xFFFF) + "." + std::to_string(value & 0xFF);
}

bool IsXexMetadataCompatible(const XexExecutionInfo& info, const GameInfo& game, std::string* error) {
  auto fail = [error](const std::string& message) {
    if (error) *error = message;
    return false;
  };

  if (info.title_id != game.title_id) {
    char actual[9], expected[9];
    std::snprintf(actual, sizeof actual, "%08X", info.title_id);
    std::snprintf(expected, sizeof expected, "%08X", game.title_id);
    return fail("The XEX title ID is " + std::string(actual) + "; expected " + expected + ".");
  }
  const auto& expected = game.xex_compatibility;
  if (expected.media_id && info.media_id != expected.media_id) {
    char actual[9], wanted[9];
    std::snprintf(actual, sizeof actual, "%08X", info.media_id);
    std::snprintf(wanted, sizeof wanted, "%08X", expected.media_id);
    return fail("The XEX Media ID is " + std::string(actual) + "; expected " + wanted + ".");
  }
  if (expected.version && info.version != expected.version) {
    return fail("The XEX version is " + XexVersionString(info.version) + "; expected " +
                XexVersionString(expected.version) + ".");
  }
  if (expected.base_version && info.base_version != expected.base_version) {
    return fail("The XEX base version is " + XexVersionString(info.base_version) + "; expected " +
                XexVersionString(expected.base_version) + ".");
  }
  return true;
}

bool IsXexCompatible(const std::string& utf8_xex, const GameInfo& game, std::string* error) {
  XexExecutionInfo info;
  if (!ReadXexExecutionInfo(utf8_xex, &info)) {
    if (error) *error = "The XEX is missing or its execution info is invalid.";
    return false;
  }
  if (!IsXexMetadataCompatible(info, game, error)) return false;

  const std::string& expected_hash = game.xex_compatibility.sha256;
  if (!expected_hash.empty()) {
    const std::string actual_hash = trg::update::FileSha256(utf8_xex);
    if (actual_hash.empty()) {
      if (error) *error = "The XEX could not be read to verify its SHA-256.";
      return false;
    }
    if (Lower(actual_hash) != Lower(expected_hash)) {
      if (error) *error = "The XEX SHA-256 does not match the codegen source image.";
      return false;
    }
  }
  return true;
}

bool IsGameDataValid(const std::string& utf8_root, const GameInfo& game, std::string* error) {
  const fs::path root = fs::u8path(utf8_root);
  if (!IsXexCompatible(Utf8(root / "default.xex"), game, error)) return false;

  for (const std::string& relative : game.required_data_files) {
    const fs::path path = root / fs::u8path(relative);
    std::error_code ec;
    if (!fs::is_regular_file(path, ec) || ec) {
      if (error) *error = "Required game data file is missing: " + relative + ".";
      return false;
    }
    if (fs::file_size(path, ec) == 0 || ec) {
      if (error) *error = "Required game data file is empty or unreadable: " + relative + ".";
      return false;
    }
  }
  return true;
}

GameSource FindGameSource(const std::string& utf8_path, uint32_t want) {
  GameSource other;  // another game's copy, when that is all there is
  std::error_code ec;
  const fs::path path = fs::u8path(utf8_path);
  auto consider = [&](const fs::path& p, bool extracted, uint32_t id) -> bool {
    if (id == 0) return false;
    if (id == want) {
      other = {Utf8(p), extracted, id};
      return true;
    }
    if (other.title_id == 0) other = {Utf8(p), extracted, id};
    return false;
  };
  if (fs::is_regular_file(path, ec)) {
    if (Lower(Utf8(path.filename())) == "default.xex")
      consider(path.parent_path(), true, ReadXexTitleId(utf8_path));
    else
      consider(path, false, ReadPackageTitleId(utf8_path));
    return other;
  }
  if (!fs::is_directory(path, ec)) return {};
  // The folder itself extracted, then a package or extracted folder up to four folders down.
  if (fs::exists(path / "default.xex", ec) && consider(path, true, ReadXexTitleId(Utf8(path / "default.xex"))))
    return other;
  fs::recursive_directory_iterator it(path, fs::directory_options::skip_permission_denied, ec), end;
  for (; !ec && it != end; it.increment(ec)) {
    if (it.depth() > 4) {
      it.disable_recursion_pending();
      continue;
    }
    std::error_code ec2;
    if (!it->is_regular_file(ec2)) continue;
    const fs::path& p = it->path();
    const std::string name = Lower(Utf8(p.filename()));
    bool match = false;
    if (name == "default.xex")
      match = consider(p.parent_path(), true, ReadXexTitleId(Utf8(p)));
    else if (it->file_size(ec2) >= 0xA000 && p.extension().empty())
      match = consider(p, false, ReadPackageTitleId(Utf8(p)));
    if (match) return other;
  }
  return other.title_id == want ? other : GameSource{"", false, other.title_id};
}

std::string InstallGameSource(trg::Task& task, const GameSource& source, const std::string& out_dir) {
  std::error_code ec;
  const fs::path out = fs::u8path(out_dir);
  fs::create_directories(out, ec);
  if (source.extracted) {
    // Copy the extracted folder, counting bytes for the progress bar.
    const fs::path from = fs::u8path(source.path);
    long long total = 0, done = 0;
    for (auto it = fs::recursive_directory_iterator(from, ec); !ec && it != fs::recursive_directory_iterator();
         it.increment(ec)) {
      std::error_code ec2;
      if (it->is_regular_file(ec2)) total += static_cast<long long>(it->file_size(ec2));
    }
    for (auto it = fs::recursive_directory_iterator(from, ec); !ec && it != fs::recursive_directory_iterator();
         it.increment(ec)) {
      if (task.cancelled()) return "Cancelled.";
      const fs::path to = out / fs::relative(it->path(), from, ec);
      std::error_code ec2;
      if (it->is_directory(ec2)) {
        fs::create_directories(to, ec2);
        continue;
      }
      if (!fs::copy_file(it->path(), to, fs::copy_options::overwrite_existing, ec2))
        return "Could not copy " + Utf8(it->path().filename()) + ": " + ec2.message();
      done += static_cast<long long>(it->file_size(ec2));
      task.Progress(done, total);
    }
    return ec ? "Could not read the folder: " + ec.message() : std::string();
  }
  stfs::StfsPackage pkg;
  std::string error;
  if (!pkg.Open(fs::u8path(source.path), &error)) return "The package could not be read: " + error;
  const bool ok = pkg.ExtractAll(out, true,
                                 [&task](const stfs::StfsEntry&, uint64_t done, uint64_t total) {
                                   task.Progress(static_cast<long long>(done), static_cast<long long>(total));
                                   return !task.cancelled();
                                 },
                                 &error);
  if (task.cancelled()) return "Cancelled.";
  return ok ? std::string() : "The package could not be extracted: " + error;
}

}  // namespace trg::hub
