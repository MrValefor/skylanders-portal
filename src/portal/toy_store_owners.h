#pragma once

// Core of Light's Toy Store mod (SkylandersCoreOfLightCoop): a two-player co-op campaign where
// every figure file is Soul-Linked to player 1 or player 2. The launcher keeps the campaign in
// campaign_save.json in the figure folder; while that file is there, the portal menu offers a
// player only the files linked to them and makes no new figures (the Toy Store hands them out).
// Without the file nothing changes.

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_map>

namespace skylanders::portal {

struct ToyStoreOwners {
  bool active = false;  // a campaign file was found and read
  // The figure files it lists, relative to the figure folder, '/' and lower case -> 0 (P1) or 1 (P2).
  std::unordered_map<std::string, uint32_t> owner_by_file;
};

// Reads <figures_dir>/campaign_save.json. A missing file gives an inactive result. A damaged one
// is active with no files, so nobody can take figures until the launcher writes it anew, rather
// than everybody taking everybody's.
ToyStoreOwners LoadToyStoreOwners(const std::filesystem::path& figures_dir);

// Whether player `user` (0-based) may put `file` (a path under figures_dir) on the portal: always
// without a campaign; with one, only a file Soul-Linked to that player. Players 3 and 4 get none.
bool ToyStoreAllows(const ToyStoreOwners& owners, const std::filesystem::path& figures_dir,
                    const std::filesystem::path& file, uint32_t user);

}  // namespace skylanders::portal
