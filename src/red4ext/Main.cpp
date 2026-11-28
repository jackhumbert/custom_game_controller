#include <RED4ext/RED4ext.hpp>
#include <RED4ext/RTTITypes.hpp>
#include <spdlog/spdlog.h>
#include "Utils.hpp"
#include <Windows.h>
#include <map>
#include <string>
#include <CyberpunkMod.hpp>
#include <RedLib.hpp>
#include <ArchiveXL.hpp>

using Query_t = void (*)(RED4ext::PluginInfo *);

enum class EDependencyStatus { FoundWithCorrectVersion, FoundWithIncorrectVersion, FoundCouldNotBeQueried, NotFound };

// The version and file of each dependency found too old, for the popup: a player with the newest release installed
// may have an older copy loaded from somewhere else, and only the path tells them where.
static std::map<std::wstring, std::wstring> g_tooOld;

// Whether the RED4ext plugin `name` (its dll name, as in red4ext/plugins/<name>/<name>.dll) is loaded or loadable, at
// minVersion or newer. Logs what it found.
static EDependencyStatus HasDependency(const wchar_t *name, RED4ext::SemVer minVersion) {
  auto handle = GetModuleHandle(name);
  if (!handle) {
    SetDllDirectory((Utils::GetRootDir() / "red4ext" / "plugins" / name).c_str());
    handle = LoadLibrary(name);
    SetDllDirectory(nullptr);
  }
  if (!handle) {
    spdlog::warn(L"{} not found", name);
    return EDependencyStatus::NotFound;
  }
  auto query = reinterpret_cast<Query_t>(GetProcAddress(handle, "Query"));
  if (!query) {
    spdlog::warn(L"{} found, but could not be queried for its version", name);
    return EDependencyStatus::FoundCouldNotBeQueried;
  }
  RED4ext::PluginInfo info{};
  query(&info);
  if (info.version >= minVersion) {
    spdlog::info(L"{} found with version {}", name, std::to_wstring(info.version));
    return EDependencyStatus::FoundWithCorrectVersion;
  }
  wchar_t path[MAX_PATH] = {};
  GetModuleFileNameW(handle, path, MAX_PATH);
  spdlog::warn(L"{} found, but too old: {} ({})", name, std::to_wstring(info.version), path);
  g_tooOld[name] = L" (found v" + std::to_wstring(info.version) + L": " + path + L")";
  return EDependencyStatus::FoundWithIncorrectVersion;
}

RED4EXT_C_EXPORT void RED4EXT_CALL RegisterTypes() {
  spdlog::info("Registering classes & types");
}

RED4EXT_C_EXPORT void RED4EXT_CALL PostRegisterTypes() {
  spdlog::info("Registering members & functions");
  RED4ext::CNamePool::Add("array:EInputKey");
}

RED4EXT_C_EXPORT bool RED4EXT_CALL Main(RED4ext::PluginHandle aHandle, RED4ext::EMainReason aReason,
                                        const RED4ext::Sdk *aSdk) {
  switch (aReason) {
  case RED4ext::EMainReason::Load: {
    Utils::CreateLogger();
    spdlog::info("Starting up Custom Game Controller {}", MOD_VERSION_STR);

    // The joystick icons are an archive registered through ArchiveXL. Keep in step with requirements.md, which the
    // shared FindArchiveXL writes.
    auto archiveXL_version = RED4EXT_SEMVER(1, 28, 0);
    auto has_archiveXL = HasDependency(L"ArchiveXL", archiveXL_version) == EDependencyStatus::FoundWithCorrectVersion;
    if (!has_archiveXL) {
      spdlog::error("Dependencies not met - the game will load without Custom Game Controller");
      auto message = fmt::format(
          L"The following Custom Game Controller requirements were not met:\n\n{}\nPlease ensure the mods above are "
          L"installed/up-to-date.",
          L"* ArchiveXL v" + std::to_wstring(archiveXL_version) + L"+" + g_tooOld[L"ArchiveXL"] + L"\n");
      MessageBoxW(nullptr, message.c_str(), L"Custom Game Controller requirements could not be found",
                  MB_SYSTEMMODAL | MB_ICONERROR);
      return false;
    }

    RED4ext::RTTIRegistrator::Add(RegisterTypes, PostRegisterTypes);
    Red::TypeInfoRegistrar::RegisterDiscovered();

    aSdk->scripts->Add(aHandle, L"packed.reds");
    aSdk->scripts->Add(aHandle, L"module.reds");
    ArchiveXL::RegisterArchive(aHandle, "custom_game_controller.archive");
    // Attaches every REGISTER_HOOK_HASH hook; one that does not resolve or attach is logged and left off.
    ModModuleFactory::GetInstance().Load(aSdk, aHandle);
    break;
  }
  case RED4ext::EMainReason::Unload: {
    spdlog::info("Shutting down");
    ModModuleFactory::GetInstance().Unload(aSdk, aHandle);
    spdlog::shutdown();
    break;
  }
  }

  return true;
}

RED4EXT_C_EXPORT void RED4EXT_CALL Query(RED4ext::PluginInfo *aInfo) {
  aInfo->name = L"Custom Game Controller";
  aInfo->author = L"Jack Humbert";
  aInfo->version = RED4EXT_SEMVER(MOD_VERSION_MAJOR, MOD_VERSION_MINOR, MOD_VERSION_PATCH);
  aInfo->runtime = RED4EXT_RUNTIME_INDEPENDENT;
  aInfo->sdk = RED4EXT_SDK_LATEST;
}

RED4EXT_C_EXPORT uint32_t RED4EXT_CALL Supports() { return RED4EXT_API_VERSION_LATEST; }
