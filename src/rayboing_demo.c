#include <stdio.h>
#include <raylib.h>
#include <stdbool.h>

#include "demo_gamemodes.h"
#include "demo_blockloader.h"
#include "demo_ball.h"
#include "paddle.h"
#include "audio.h"
#include "intro.h"
#include "scoreboard.h"
#include "window.h"
#ifdef DEBUG_COMMANDS
#include "debug_commands.h"
#endif

bool mouseControls = true;

bool ValidateParamFilename(int argumentCount, char* arguments[]);
void ReleaseResources(void);
void UpdatePaddleInput(void);

int main(int argumentCount, char* arguments[]) {
    SetTraceLogLevel(LOG_NONE);

    int rtnCode = 1;
    bool windowInitialized = false;

    // must InitGameWindow before loading textures (creates window + render target)
    InitGameWindow();
    windowInitialized = true;

    // If no filename was provided on the command line, show the intro/start menu
    // and wait for the player to press Enter/Space. After the intro returns,
    // continue with normal initialization (textures/audio/etc.).
    if (argumentCount == 1)
    {
        ShowIntroScreen();

        // If the window was closed while on the intro screen, exit now.
        if (WindowShouldClose())
        {
            if (windowInitialized)
                CloseWindow();
            ReleaseResources();
            return rtnCode;
        }
        SetGameMode(MODE_INITGAME);
    }

    if (!ValidateParamFilename(argumentCount, arguments))
    {
        // Validation only fails for incorrect command-line usage or bad file
        // when an argument was supplied. If it fails here, halt.
        fprintf(stderr, "Program halt on map validation");
    }
    else if (!loadBlockTextures()) {
        fprintf(stderr, "Program halt on iniitalize block texture");
    }
    else if (!InitialisePaddle()) {
        fprintf(stderr, "Program halt on initialize paddle");
    }
    else if (!InitializeBall()) {
        fprintf(stderr, "Program halt on initialize ball");
    }
    else if (!initAudioFiles()) {
        fprintf(stderr, "Program halt on initialize sounds");
    }
    else {

        initializePlayArea();
        SetGameMode(MODE_INITGAME);
        rtnCode = 0;
    }

    // If no filename was provided, supply the default level path
    const char* defaultLevel = "resource/levels/level01.data";

    // main game loop
    // main game loop
    GAME_MODES currentMode = GetGameMode();
    while (currentMode != MODE_EXIT)
    {
#ifdef DEBUG_COMMANDS
        PollDebugCommands(currentMode == MODE_PLAY);
#endif
        UpdatePaddleInput();

        // Handle game modes
        switch (currentMode)
        {
        case MODE_INITGAME: {
            const char* levelPath = NULL;
            if (argumentCount == 2) {
                levelPath = arguments[1];           // use provided filename
            }
            else {
                levelPath = defaultLevel;           // fall back to default level
            }

            RunInitGameMode(levelPath);             // always run init
            break;
        }


        case MODE_PLAY:
            RunPlayMode();
            break;

        case MODE_WIN: {
            // Let the win screen handle the Space/Enter prompt that advances
            // to the next level. Previously this branch fell through to the
            // "retry" path whenever the player still had lives, so winning
            // simply reloaded the same level.
            RunEndMode();
            break;
        }

        case MODE_LOSE: {
            if (GetLivesRemaining() > 0) {
                // The player still has attempts left: retry the current level.
                SetGameMode(MODE_INITGAME);
            }
            else {
                //out of lives, show scoreboard and end
                RunEndMode();

				LoadHighScores("scores.txt"); // Load existing high scores

                int lastScore = GetCurrentScore();
                bool isHighScore = CheckIfHighScore(lastScore); // Function to check if lastScore is a high score
                if (isHighScore) { 
                    ScoreInputScreen(lastScore, isHighScore); // Show scoreboard screen
				}
				ShowScoreBoard(); // Always Show scoreboard after end

                // Safety check for window close
                if (WindowShouldClose()) { //if window closed during scoreboard
                    SetGameMode(MODE_EXIT); // set mode to exit
                }
                else { //otherwise restart game
                    SetGameMode(MODE_INITGAME);
                    ResetScore();
                }
            }
            break;
        }
        case MODE_CANCEL: {
            RunEndMode();

            //show scoreboard after end + safety save scores
			
			ShowScoreBoard();

            // Safety check for window close
            if (WindowShouldClose()) { //if window closed during scoreboard
                SetGameMode(MODE_EXIT); // set mode to exit
            }
            else { //otherwise restart game
                SetGameMode(MODE_INITGAME);
                ResetScore();
            }
            break;

        }
        default:
            SetGameMode(MODE_CANCEL);
            break;
        }

        if (WindowShouldClose()) SetGameMode(MODE_EXIT);
        currentMode = GetGameMode();
    }



    if (windowInitialized) FreeGameWindow();
    ReleaseResources();

	//always save scores on exit
	saveHighScores("scores.txt"); // Load existing high scores
    // exit program
    return rtnCode;
}

bool ValidateParamFilename(int argumentCount, char* arguments[]) {

    // If no filename provided, that's OK (we'll show the intro and use default level).
    if (argumentCount == 1)
        return true;

    // If a filename is provided, ensure it exists and can be opened.

    if (argumentCount == 2) {
        const char* fileName = arguments[1];
        FILE* file = fopen(fileName, "r");
        if (!file) {
            fprintf(stderr, "File '%s' does not exist or cannot be opened.\n", fileName);
            return false;
        }
        else {
            fprintf(stdout, "Running Rayboing with map '%s'\n", fileName);
            fclose(file);
            return true;
        }
    }

    // Any other argument usage is invalid.
    fprintf(stderr, "Usage: %s <filename>\n", arguments[0]);
    return false;
}

void ReleaseResources(void)
{
    FreePaddle();
    FreeBall();
    freeBlockTextures();
    FreeAudioSystem();
}

void UpdatePaddleInput(void)
{
    if (IsGamePaused())
        return;
    if (IsKeyPressed(KEY_M))
    {
        mouseControls = !mouseControls;
        printf("M pressed, mouseControls = %d\n", mouseControls);
    }

    if (mouseControls)
    {
        // paddle follows the actual cursor in game space; no cursor warping
        // (SetMousePosition resets raylib's mouse delta state and truncation
        // feedback through the transform caused drift/jitter after resizes)
        Vector2 mousePos = GetGameMousePosition();
        SetPaddlePosition(mousePos.x);
    }
    else
    {
        // EnableCursor();
        if (IsKeyDown(KEY_LEFT))
            MovePaddle(PADDLE_LEFT);
        if (IsKeyDown(KEY_RIGHT))
            MovePaddle(PADDLE_RIGHT);
    }

    // Optional toggles
    if (IsKeyPressed(KEY_R))
        ToggleReverse();
    if (IsKeyPressed(KEY_Z))
        ChangePaddleSize(SIZE_DOWN);
    if (IsKeyPressed(KEY_X))
        ChangePaddleSize(SIZE_UP);
}

