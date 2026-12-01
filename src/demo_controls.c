#include <stdbool.h>
#include <raylib.h>
#include "demo_controls.h"

// ----- Keyboard input -----
bool IsInputPaddleLeft(void) {
    return IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A);
}

bool IsInputPaddleRight(void) {
    return IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D);
}

bool IsInputQuitGame(void) {
    return IsKeyPressed(KEY_Q);
}

bool IsInputReleaseBall(void) {
    return IsKeyPressed(KEY_SPACE);
}

bool IsInputRestartAfterEnd(void) {
    return IsKeyPressed(KEY_SPACE);
}

bool IsInputSkipLevel(void) {
    return IsKeyPressed(KEY_N);
}

// Shift+P, because plain P is the pause key (see RunPlayMode).
bool IsInputPreviousLevel(void) {
    return IsKeyPressed(KEY_P) && (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT));
}
