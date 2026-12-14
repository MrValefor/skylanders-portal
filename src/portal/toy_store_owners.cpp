#include "portal/toy_store_owners.h"

#include <fstream>
#include <sstream>
#include <system_error>

#include "portal/json_value.h"

namespace skylanders::portal {

namespace {

std::string Fold(std::string s) {
  for (char& c : s) {
    if (c == '\\') c = '/';
    if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
  }
  return s;
}

std::string Utf8(const std::filesystem::path& path) {
  const std::u8string u8 = path.generic_u8string();
  return std::string(u8.begin(), u8.end());
}

}  // namespace

ToyStoreOwners LoadToyStoreOwners(const std::filesystem::path& figures_dir) {
  ToyStoreOwners owners;
  const std::filesystem::path file = figures_dir / "campaign_save.json";
  std::error_code ec;
  if (!std::filesystem::exists(file, ec)) return owners;
  owners.active = true;
  std::ifstream in(file, std::ios::binary);
  std::ostringstream text;
  text << in.rdbuf();
  const std::optional<Json> json = Json::Parse(text.str());
  if (!json || json->Get("format").AsInt() != 1) return owners;
  for (const auto& [key, figure] : json->Get("figures").AsObject()) {
    const std::string owner = figure.Get("owner").AsString();
    if (owner != "P1" && owner != "P2") continue;
    for (const Json& f : figure.Get("files").AsArray()) {
      owners.owner_by_file[Fold(f.AsString())] = owner == "P1" ? 0u : 1u;
    }
  }
  return owners;
}

bool ToyStoreAllows(const ToyStoreOwners& owners, const std::filesystem::path& figures_dir,
                    const std::filesystem::path& file, uint32_t user) {
  if (!owners.active) return true;
  std::error_code ec;
  std::filesystem::path relative = file.is_absolute() ? std::filesystem::relative(file, figures_dir, ec) : file;
  if (ec) return false;
  auto it = owners.owner_by_file.find(Fold(Utf8(relative.lexically_normal())));
  return it != owners.owner_by_file.end() && it->second == user;
}

}  // namespace skylanders::portal
