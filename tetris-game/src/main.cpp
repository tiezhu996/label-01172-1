#include "game.h"
#include <cstdio>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

Game* g_game = nullptr;
Uint32 g_lastTime = 0;

void emscriptenMainLoop() {
    if (g_game && g_game->isRunning()) {
        g_game->tick();
    }
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    
    g_game = new Game();
    
    if (!g_game->init()) {
        printf("Game initialization failed!\n");
        delete g_game;
        return 1;
    }
    
    printf("Tetris game started!\n");
    printf("Controls:\n");
    printf("  Arrow Keys: Move/Rotate\n");
    printf("  Space: Hard Drop\n");
    printf("  P: Pause\n");
    printf("  R: Restart\n");
    
    // 设置 60 FPS 的主循环
    emscripten_set_main_loop(emscriptenMainLoop, 60, 1);
    
    delete g_game;
    g_game = nullptr;
    return 0;
}

#else

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    
    Game game;
    
    if (!game.init()) {
        printf("Game initialization failed!\n");
        return 1;
    }
    
    printf("Tetris game started!\n");
    printf("Controls:\n");
    printf("  Arrow Keys: Move/Rotate\n");
    printf("  Space: Hard Drop\n");
    printf("  P: Pause\n");
    printf("  R: Restart\n");
    printf("  ESC: Quit\n");
    
    game.run();
    
    return 0;
}

#endif
