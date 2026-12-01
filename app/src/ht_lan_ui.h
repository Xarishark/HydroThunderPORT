#pragma once
// LAN play: in-game name and join-by-IP screens.
//
// The game's menus are data (a node graph inside Base.apf) with no hook for new
// items, so these two screens are drawn over the game by HtLanOverlay. On the
// Multiplayer screens a hint offers them: hold Y for the player name, hold Back to
// join by IP. Holding (about a second) keeps the quick tap for the game, where Y
// and Back already mean Refresh, Change Track, Invite Friends or Recover.
//
// Input reaches the game through XamInputGetState (ht_lan_xam.cpp), which hands each
// pad to FilterPad below: while a screen is open the game sees an idle controller.
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace rex::ui {
class ImGuiDrawer;
class ImGuiDialog;
}  // namespace rex::ui

namespace ht::lan {

// Implemented in ht_lan_xam.cpp.
bool PlayEnabled();
// On a Multiplayer screen, not in an online lobby/race or a split-screen race.
bool InMultiplayerMenus();
// The Join Game list (after a search, until a join or Back).
bool OnJoinList();
void LeaveJoinList();
// Trusts `ip` (host order) even outside the LAN ranges, as a player typed it, and
// asks it for games right away.
void JoinAddress(uint32_t ip);
// A saved address (ht_lan_peers) was added or removed in the settings panel. A running
// discovery starts or stops asking and trusting it; otherwise nothing happens until a
// Multiplayer screen starts discovery, which reads ht_lan_peers.
void SavedPeerChanged(uint32_t ip, bool saved);

// Implemented in ht_lan_panel.cpp. `gamepad` is the guest X_INPUT_GAMEPAD (big-endian).
void FilterPad(uint32_t user, uint8_t* gamepad);
std::unique_ptr<rex::ui::ImGuiDialog> CreateOverlay(rex::ui::ImGuiDrawer* drawer,
                                                    std::filesystem::path config_path);

// Shared by these screens and the settings panel's Multiplayer tab (F5).
// Renames local player `user` (0-3): the profile the game reads, ht_player_name_N and
// the config file. Returns the name as stored, or empty (and changes nothing) when
// `name` has no usable characters.
std::string SetPlayerName(uint32_t user, std::string_view name,
                          const std::filesystem::path& config_path);
// Sets ht_lan_peers to `entries` and writes it to the config file.
void SavePeerList(const std::vector<std::string>& entries,
                  const std::filesystem::path& config_path);

}  // namespace ht::lan
