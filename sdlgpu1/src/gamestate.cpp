#include "gamestate.hpp"
#include "setting.hpp"

void init_gamestate(GameState* const game_state)
{
    if (nullptr == game_state) {
        return;
    }
    game_state->window_name = Setting::WINDOW_NAME;
    init_path(game_state->path);
}

void init_path(Path& path)
{
    path.base = SDL_GetBasePath();
    char* pref_dir = SDL_GetPrefPath(Setting::ORG_NAME, Setting::GAME_NAME);
    if (nullptr != pref_dir) {
        SDL_Log("Current preference directory: %s", pref_dir);
        SDL_strlcpy(path.preference.data(), pref_dir, sizeof(path.preference));
        SDL_free(pref_dir); // You must free the returned string
    }
    path.save = SDL_GetUserFolder(SDL_FOLDER_SAVEDGAMES);
    path.screenshot = SDL_GetUserFolder(SDL_FOLDER_SCREENSHOTS);
    path.video = SDL_GetUserFolder(SDL_FOLDER_VIDEOS);
}