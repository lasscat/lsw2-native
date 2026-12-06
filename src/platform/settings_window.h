#ifndef LSW2_NATIVE_SETTINGS_WINDOW_H
#define LSW2_NATIVE_SETTINGS_WINDOW_H

#include "desktop.h"

typedef enum DesktopSettingsAction {
    SETTINGS_NONE, SETTINGS_APPLY, SETTINGS_CANCEL, SETTINGS_CHOOSE_FOLDER,
    SETTINGS_OPEN_CRASH_LOGS, SETTINGS_OPEN_DEBUG_TOOLS
} DesktopSettingsAction;

bool settings_window_open(SDL_Window *parent, const DesktopConfig *current, bool crash_recording_full);
SDL_Window *settings_window_get(void);
const DesktopConfig *settings_window_draft(void);
DesktopSettingsAction settings_window_event(const SDL_Event *event, bool dialog_pending);
void settings_window_folder(const char *path);
void settings_window_error(const char *message);
void settings_window_close(void);

#endif
