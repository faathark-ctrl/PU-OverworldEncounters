// Overworld Encounters (OWE) - SwSh-style visible wild Pokemon for Pokemon Ultra Sun / Ultra Moon.
// See docs/DESIGN.md for the architecture and docs/RE_NOTES.md for how every address was found.
#include <3ds.h>
#include <CTRPluginFramework.hpp>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdarg>
#include "GameOffsets.hpp"
#include "Owe.hpp"

namespace OWE { static CTRPluginFramework::File *g_log = nullptr; }
namespace CTRPluginFramework {
using namespace OWE;

// ---------------------------------------------------------------------------------------------
// Logging (sdmc:/luma/plugins/<tid>/owe_log.txt) - kept small; essential for remote debugging.
// ---------------------------------------------------------------------------------------------
} namespace OWE {
void Log(const char *fmt, ...) {
    if (!g_log) return;
    char buf[256];
    va_list va; va_start(va, fmt); int n = vsnprintf(buf, sizeof(buf) - 2, fmt, va); va_end(va);
    if (n < 0) return;
    if (n > (int)sizeof(buf) - 2) n = sizeof(buf) - 2;
    buf[n++] = '\n';
    g_log->Write(buf, n);
    g_log->Flush();
}
} namespace CTRPluginFramework {
static void InitLog(u64 tid) {
    char path[96];
    snprintf(path, sizeof(path), "/luma/plugins/%016llX/owe_log.txt", tid);
    static File f;
    if (File::Open(f, path, File::WRITE | File::CREATE | File::TRUNCATE) == 0) OWE::g_log = &f;
}

// ---------------------------------------------------------------------------------------------
// Menu
// ---------------------------------------------------------------------------------------------
static bool OsdDebug(const Screen &screen) {
    if (!screen.IsTop) return false;
    char line[96];
    snprintf(line, sizeof(line), "OWE fr=%08lX tbl=%d grass=%d spawned=%d", (unsigned long)Owe::FieldRoBase(),
             Owe::Dbg().lastTable, Owe::Dbg().playerInGrass, Owe::Dbg().active);
    screen.Draw(line, 4, 4, Color::White, Color::Black);
    snprintf(line, sizeof(line), "pos %.0f %.0f %.0f  patch=%d attr=%08lX", Owe::Dbg().px, Owe::Dbg().py, Owe::Dbg().pz,
             Owe::Dbg().patchCells, (unsigned long)Owe::Dbg().lastAttr);
    screen.Draw(line, 4, 14, Color::White, Color::Black);
    snprintf(line, sizeof(line), "%s", Owe::Dbg().msg);
    screen.Draw(line, 4, 24, Color::Yellow, Color::Black);
    return true;
}

// Menu entries are "action" entries (selected with A); their name shows the current state.
static void ToggleEnabled(MenuEntry *e) {
    Owe::Cfg().enabled = !Owe::Cfg().enabled;
    e->Name() = Owe::Cfg().enabled ? "Overworld encounters: ON" : "Overworld encounters: OFF";
}
static void ToggleDebug(MenuEntry *e) {
    static bool on = false;
    on = !on;
    if (on) OSD::Run(OsdDebug); else OSD::Stop(OsdDebug);
    e->Name() = on ? "Debug overlay: ON" : "Debug overlay: OFF";
}

void PatchProcess(FwkSettings &settings) {
    settings.ThreadPriority = 0x30;
}

void OnProcessExit(void) { Owe::Shutdown(); }

int main(void) {
    u64 tid = Process::GetTitleID();
    InitLog(tid);
    u16 ver = Process::GetVersion();
    Log("OWE start tid=%016llX ver=%u", tid, ver);

    PluginMenu *menu = new PluginMenu("Overworld Encounters", 0, 7, 0,
        "Ultra Moon v1.0 / Expansion 1.42 / Randomizer v0.2.\n"
        "Walk into a visible wild Pokemon in the grass to start a battle.");
    menu->SynchronizeWithFrame(true);

#ifdef OWE_TEST_OVERLAY
    OSD::Run(OWE::Icons_Draw);
#endif
#ifdef OWE_TEST_AUTOBATTLE
    Owe::Cfg().debugAutoBattle = true;
#endif
#ifdef OWE_TEST_ICONS
    Owe::Cfg().iconMode = true;
    OSD::Run(OWE::Icons_Draw);
#endif
#ifdef OWE_TEST_SPECIES
    Owe::Cfg().debugSpecies = OWE_TEST_SPECIES;
    Owe::Cfg().debugForm = OWE_TEST_FORM;
    Owe::Cfg().verboseLog = true;
#ifdef OWE_TEST_HEAP
    Owe::Cfg().perModelHeap = OWE_TEST_HEAP;
#endif
#endif
    if (!Owe::Init(tid, ver)) {
        Log("Required game build or plugin hooks unavailable");
        OSD::Notify("OWE inactive: check owe_log.txt", Color::Red);
        *menu += new MenuEntry("Compatibility check failed", nullptr, [](MenuEntry *) {
            MessageBox("This plugin needs Ultra Moon v1.0, Expansion 1.42 and Dynamic Randomizer v0.2. See owe_log.txt.")();
        });
        menu->Run();
        delete menu;
        return 0;
    }
    OSD::Notify("OWE loaded. Enable encounters in SELECT.");

    *menu += new MenuEntry("Overworld encounters: OFF", nullptr, ToggleEnabled,
        "ON: wild Pokemon appear in tall grass and random grass encounters are disabled.\n"
        "OFF: the installed randomizer handles encounters.");
    *menu += new MenuEntry("Party follower: ON", nullptr, [](MenuEntry *e) {
        Owe::Cfg().partyFollower = !Owe::Cfg().partyFollower;
        e->Name() = Owe::Cfg().partyFollower ? "Party follower: ON" : "Party follower: OFF";
    }, "Show your lead party Pokemon in the field while overworld encounters are enabled.");
    *menu += new MenuEntry("Pokemon display: 3D models", nullptr, [](MenuEntry *e) {
        if (!Owe::Cfg().iconMode && !Icons_Available()) {
            MessageBox("2D mode needs a valid owe_icons.bin and a compatible field camera. See owe_log.txt.")();
            return;
        }
        Owe::Cfg().iconMode = !Owe::Cfg().iconMode;
        if (Owe::Cfg().iconMode) OSD::Run(OWE::Icons_Draw); else OSD::Stop(OWE::Icons_Draw);
        e->Name() = Owe::Cfg().iconMode ? "Pokemon display: 2D icons (performance)" : "Pokemon display: 3D models";
    }, "3D models: the Pokemon's own animated model.\n"
       "2D icons: its PC box icon instead - much lighter (no models, no extra memory).\n"
       "Needs owe_icons.bin next to the plugin.");
    *menu += new MenuEntry("Pokemon cries: OFF (Expansion default)", nullptr, [](MenuEntry *e) {
        Owe::Cfg().cries = !Owe::Cfg().cries;
        e->Name() = Owe::Cfg().cries ? "Pokemon cries: ON" : "Pokemon cries: OFF";
    }, "Now and then a Pokemon in the grass calls out (rarely).");
    *menu += new MenuEntry("Model limit: 2", nullptr, [](MenuEntry *e) {
        int &limit = Owe::Cfg().maxModels;
        limit = limit % 3 + 1;
        e->Name() = Utils::Format("Model limit: %d", limit);
    }, "Two slots allow a follower and a wild Pokemon. One uses less memory. Three allows an extra model if memory is available.");
    *menu += new MenuEntry("Species pool: Expansion", nullptr, [](MenuEntry *e) {
        Owe::Cfg().expansionPool = !Owe::Cfg().expansionPool;
        e->Name() = Owe::Cfg().expansionPool ? "Species pool: Expansion" : "Species pool: 1-807";
    }, "Expansion: Gen 1-9 base forms supported by the v0.2 pool. Changes apply to new spawns.");
    *menu += new MenuEntry("Debug overlay: OFF", nullptr, ToggleDebug, "Shows internal state on the top screen.");
    *menu += new MenuEntry("Force spawn now (debug)", nullptr, [](MenuEntry *) {
        Owe::Cfg().debugForceSpawn = true;
        MessageBox("A Pokemon will appear as soon as you are in tall grass.")();
    }, "Spawns a Pokemon right away (you must have walked in this patch of grass first).");

    menu->Run();
    delete menu;
    return 0;
}

} // namespace CTRPluginFramework
