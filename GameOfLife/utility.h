#pragma once
#include <crtdbg.h>

typedef std::vector<std::vector<bool>> Grid;

enum : uint16_t
{
    TOOLBAR_PLAY_BTN = 10000,
    TOOLBAR_PAUSE_BTN = 10001,
    TOOLBAR_NEXT_BTN = 10002,
    TOOLBAR_CLEAR_BTN = 10003,

    TIMER_ID = 10200
};

/**
 * @brief Cell structure
 */
struct Cell
{
    bool IsAlive = false;
    int AliveNeighbors = 0;
};

/**
 * @brief Memory leak detector
 */
inline void MemoryLeakDetector()
{
    #if defined _MSC_VER && defined _DEBUG

        // Change this number to the line number the Output window shows you
        // to follow a memory leak. Put -1 to disable.
        #define MEMORY_LEAK_LINE (-1)

        _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
        _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
        _CrtSetBreakAlloc(MEMORY_LEAK_LINE);

    #endif
}
