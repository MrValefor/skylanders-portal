// toy_store_owners.h: which player a Toy Store campaign lets put a figure file on the portal.

#include <filesystem>
#include <fstream>

#include "portal/toy_store_owners.h"
#include "test_util.h"

namespace fs = std::filesystem;
using namespace skylanders::portal;

static void Write(const fs::path& p, const char* text) {
  fs::create_directories(p.parent_path());
  std::ofstream(p, std::ios::binary) << text;
}

int main() {
  const fs::path root = fs::temp_directory_path() / "toy_store_owners_test" / "Figures";
  fs::remove_all(root.parent_path());
  fs::create_directories(root);

  // No campaign: everybody takes everything, as before the mod.
  ToyStoreOwners none = LoadToyStoreOwners(root);
  CHECK(!none.active);
  CHECK(ToyStoreAllows(none, root, root / "Giants" / "Bouncer.dump", 1));

  Write(root / "campaign_save.json", R"({"format": 1, "figures": {
    "110-4614": {"owner": "P1", "files": ["Giants/Bouncer.dump"]},
    "2004-8192": {"owner": "P2", "files": ["Swap Force/Blast Zone Top.dump", "Swap Force/Blast Zone Bottom.dump"]}
  }})");
  ToyStoreOwners owners = LoadToyStoreOwners(root);
  CHECK(owners.active);
  CHECK(ToyStoreAllows(owners, root, root / "Giants" / "Bouncer.dump", 0));
  CHECK(!ToyStoreAllows(owners, root, root / "Giants" / "Bouncer.dump", 1));
  CHECK(ToyStoreAllows(owners, root, root / "swap force" / "BLAST ZONE BOTTOM.dump", 1));
  CHECK(ToyStoreAllows(owners, root, fs::path("Swap Force") / "Blast Zone Top.dump", 1));
  CHECK(!ToyStoreAllows(owners, root, root / "Swap Force" / "Blast Zone Top.dump", 0));
  CHECK(!ToyStoreAllows(owners, root, root / "Giants" / "Tree Rex.dump", 0));  // not in the campaign
  CHECK(!ToyStoreAllows(owners, root, root / "Giants" / "Bouncer.dump", 2));    // a third player

  // A damaged campaign file: nobody takes anything until the launcher writes it again.
  Write(root / "campaign_save.json", "{\"format\": 1, ");
  ToyStoreOwners damaged = LoadToyStoreOwners(root);
  CHECK(damaged.active && damaged.owner_by_file.empty());
  CHECK(!ToyStoreAllows(damaged, root, root / "Giants" / "Bouncer.dump", 0));

  fs::remove_all(root.parent_path());
  return Finish("toy_store_owners");
}
