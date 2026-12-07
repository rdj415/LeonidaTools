// Leonida Tools - entry point. Two script fibers: the UI fiber (input, menu, per-frame features, HUD) never
// waits; the worker fiber (jobs.cpp) runs anything that has to wait for the game. Only one copy runs a
// game (instance.cpp): any other copy's UI fiber waits in instance::waitForTurn and does nothing.
#include "leonida.h"

HMODULE g_module = nullptr;
bool g_unloaded = false;

namespace {
int buildModsMenu() {
    const int id = ui::create("Mods");
    ui::get(id).rebuild = [](ui::Menu& menu) {
        const std::wstring dir = util::moduleDir();
        const auto log = util::readLines(dir + L"ViceHook.log");
        std::vector<std::string> plugins;
        WIN32_FIND_DATAW entry{};
        const HANDLE search = FindFirstFileW((dir + L"*.asi").c_str(), &entry);
        if (search != INVALID_HANDLE_VALUE) {
            do {
                if (!(entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                    plugins.push_back(util::toUtf8(entry.cFileName));
            } while (FindNextFileW(search, &entry));
            FindClose(search);
        }
        std::sort(plugins.begin(), plugins.end());
        for (const auto& plugin : plugins) {
            const std::string loaded = "plugin " + plugin + " loaded";
            const bool confirmed = std::any_of(log.begin(), log.end(), [&](const std::string& line) {
                return line.find(loaded) != std::string::npos;
            });
            menu.info(plugin,
                confirmed ? "ViceHook reported loading this plugin in its log."
                          : "Found in the mods folder. No matching load entry in the ViceHook log.",
                [confirmed] { return confirmed ? "Loaded" : "Unconfirmed"; });
        }
        if (plugins.empty())
            menu.info("No ASI files found", "Put ViceHook-compatible plugins in the mods folder.");
    };
    return id;
}

void buildMenus() {
    const int home = ui::create("Main Menu", "main_menu");  // id 0: where the menu opens
    const int playerM = player::buildMenu();
    const int spawner = vehicles::buildSpawner();
    const int vopts = vehicles::buildOptions();
    const int weaponsM = weapons::buildMenu();
    const int pedM = peds::buildMenu();
    const int wardrobeM = wardrobe::buildMenu();
    const int animsM = anims::buildMenu();
    const int npcM = npc::buildMenu();
    const int guardsM = bodyguards::buildMenu();
    const int creator = freecam::buildMenu();
    const int locs = locations::buildMenu();
    const int marks = bookmarks::buildMenu();
    const int worldM = world::buildWorld();
    const int visualsM = visuals::buildMenu();
    const int timeM = world::buildTime();
    const int mission = world::buildMission();
    const int modsM = buildModsMenu();
    const int settingsM = settingsm::buildMenu();

    ui::get(creator).link("Saved Locations", marks, "Your named X, Y, Z bookmarks.");
    ui::get(pedM).link("Wardrobe (Jason & Lucia)", wardrobeM, "Every piece of clothing, hairstyle, tattoo and accessory in the game.");
    ui::get(pedM).link("Animations", animsM, "Every scenario animation in the game, on you or the peds around you.");
    ui::get(home)
        .link("Locations & Fast Travel", locs, "Teleport to 1,400+ named places: search, nearest, by region or category, interiors.")
        .link("Waypoints & Bookmarks", marks, "Waypoint teleport, custom coordinates and your saved spots.")
        .link("Garage & Vehicle Spawner", spawner, "Every vehicle in the game by category, spawn inside, despawn previous.")
        .link("Vehicle Tuning & Options", vopts, "Speedometer, repair, performance, indestructible, paint.")
        .link("Character & Vitals", playerM, "God mode, invisibility, noclip, first person, wanted level, cash, vitals.")
        .link("Arsenal & Weapons", weaponsM, "Every weapon by name, loadouts, infinite ammo, explosive rounds and gun modes.")
        .link("Wardrobe & Style", wardrobeM, "Jason's and Lucia's clothing, hair, tattoos and accessories: what they wear now, and every item in the game.")
        .link("World & Environment", worldM, "Freeze traffic and peds, riot mode, clear area, density.")
        .link("Time & Weather", timeM, "Slow motion, time-of-day scrubber, weather.")
        .link("Camera & Freecam", creator, "Ghost Observer, detached freecam, saved locations.")
        .link("Visuals & Radar", visualsM, "ESP for peds and vehicles, waypoint marker, crosshair, radar, info panel, hide from capture.")
        .link("Squad & Bodyguards", guardsM, "Armed guards that follow you, ride with you and fight anyone who comes for you.")
        .link("Peds & Morphing", pedM, "Spawn any ped beside you, or become one. Story, police, gangs, animals and the rest.")
        .link("NPC Director", npcM, "Director mode: scan, select, marker, and command nearby peds.")
        .link("Scenarios & Animations", animsM, "Every scenario animation in the game (dance, smoke, sit, lean, phone, workout...), on you or nearby peds.")
        .link("Mission Control", mission, "Force a mission fail.")
        .link("Installed Mods", modsM, "Installed ASI plugins and load reports from ViceHook.")
        .link("Interface & Settings", settingsM, "Position, themes, colours, hotkeys, clean recording mode, diagnostics.");
}

void uiMain() {
    // One UI per copy: a host that starts this script twice gets one menu, not two that both act on every key.
    static bool started = false;
    if (started) {
        util::log("UI script started a second time in this copy: the second one stops");
        return;
    }
    started = true;
    instance::waitForTurn();  // another copy of Leonida Tools may already run this game: then nothing below runs
    srand(GetTickCount());
    settingsm::load();
    speedometer::load();
    visuals::load();
    models::load();
    bookmarks::load();
    locations::load();
    buildMenus();

    // One log line for the start (the notification says the same, so it isn't logged a second time).
    const uint32_t ver = getGameVersion();
    const std::string key = ui::keyName(ui::hotkey(ui::Hotkey::Menu));
    util::log("v%s ready (game %u, ViceHook %06X, %s): %s opens the menu", LEONIDA_VERSION_STRING, ver, getHookVersion(),
              ui::layerName(), key.c_str());
    if (ver != LEONIDA_GAME_BUILD)
        util::toast(LEONIDA_NAME " v%s: untested game build %u (made for " LEONIDA_GAME_BUILD_STR ")", LEONIDA_VERSION_STRING, ver);
    else
        util::toast(LEONIDA_NAME " v%s ready: %s opens the menu (pad: RB + d-pad left)", LEONIDA_VERSION_STRING, key.c_str());

    bool recovered = false;
    double last = util::now();
    for (;;) {
        const double now = util::now();
        const float dt = float(std::min(0.1, std::max(0.0, now - last)));
        last = now;
        if (!instance::heartbeat(now)) {  // another copy took this game over: stand by until it's ours again
            instance::waitForTurn();
            last = util::now();
            continue;
        }
        if (!g_unloaded) {
            if (!recovered && game::me().valid()) {
                freecam::recoverAfterReload();
                noclip::recoverAfterReload();
                recovered = true;
            }
            ui::tick(now, dt);  // input first: features below read this frame's keys
            if (ui::keyPressed(ui::hotkey(ui::Hotkey::CleanMode)) && !ui::textInputActive() && !ui::capturingKey()) {
                ui::settings.cleanMode = !ui::settings.cleanMode;
                if (!ui::settings.cleanMode) util::notify("Clean recording mode off");
            }
            models::validateSome(40);
            game::learnRotationUnits();
            game::trackAim(now);
            player::tick(now);
            weapons::tick(now);
            vehicles::tick(now);
            speedometer::tick(now);
            visuals::tick(now);
            peds::tick();
            game::transformTick(now);
            npc::tick(now);
            bodyguards::tick(now);
            world::tick(now);
            noclip::tick(now, dt);
            freecam::tick(now, dt);
            firstperson::tick(now);
            selftest::tick(now);
            lab::tick(now);
            npc::drawHud();
            freecam::drawHud();
            noclip::drawHud();
            visuals::draw();
            speedometer::draw();
        }
        WAIT(0);
    }
}
}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        g_module = module;
        DisableThreadLibraryCalls(module);
        scriptRegister(module, uiMain);
        scriptRegister(module, jobs::workerMain);
        keyboardHandlerRegister(ui::onKeyboard);
        break;
    case DLL_PROCESS_DETACH:
        firstperson::shutdown();  // puts the game's camera call and view request back (no natives)
        keyboardHandlerUnregister(ui::onKeyboard);
        scriptUnregister(module);
        instance::release();      // a copy that waits can take the game over (no natives)
        break;
    }
    return TRUE;
}
