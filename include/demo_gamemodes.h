#ifndef _DEMO_GAMEMODES_H_
#define _DEMO_GAMEMODES_H_
#include <stdbool.h>

#include <stdbool.h>

typedef enum {
    MODE_INITGAME,
    MODE_PLAY,
    MODE_WIN,
    MODE_LOSE,
    MODE_CANCEL,
    MODE_EXIT
} GAME_MODES;

GAME_MODES GetGameMode(void);
void SetGameMode(GAME_MODES mode);

void RunInitGameMode(const char *fileName);
void RunPlayMode(void);
void RunEndMode(void);

void LoseLife(void);
int GetLivesRemaining(void);
bool IsGamePaused(void);

bool AdvanceToLevel(int delta);

#endif // _DEMO_GAMEMODES_H_
