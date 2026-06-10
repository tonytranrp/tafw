#include <raylib.h>

#include <stdlib.h>
#include <string.h>

static unsigned parse_seconds_arg(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (strcmp(argv[i], "--seconds") == 0) {
            int seconds = atoi(argv[i + 1]);
            return seconds > 0 ? (unsigned)seconds : 0;
        }
    }

    return 0;
}

int main(int argc, char** argv) {
    const unsigned seconds = parse_seconds_arg(argc, argv);

    InitWindow(800, 480, "TAFW raylib research window");

    double close_at = seconds > 0 ? GetTime() + seconds : 0.0;

    while (!WindowShouldClose() && (close_at == 0.0 || GetTime() < close_at)) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("TAFW raylib research window", 24, 24, 24, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
