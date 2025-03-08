#pragma once
#include <crtdbg.h>
#include <random>

typedef std::vector<std::vector<bool>> Grid;
typedef std::vector<std::vector<int>> Neighbors;

enum : uint16_t
{
    TOOLBAR_PLAY_BTN = 10000,
    TOOLBAR_PAUSE_BTN = 10001,
    TOOLBAR_NEXT_BTN = 10002,
    TOOLBAR_CLEAR_BTN = 10003,

    MENU_BAR_OPTIONS_SETTINGS = 10100,
    MENU_BAR_OPTIONS_RANDOM = 10101,
    MENU_BAR_OPTIONS_RANDOM_SEED = 10102,

    MENU_BAR_VIEW_SHOW_NEIGHBORS = 10200,

    TIMER_ID = 10900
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

/**
 * @brief generates a random number between min and max
 * see: "https://en.cppreference.com/w/cpp/numeric/random"
 * @param range1 - the minimum value
 * @param range2 - the maximum value
 * @param seed - the optional seed value uses random_device if not provided
 * @return a random number between min and max
 */
static int RandomNumberGenerator(const int range1 = 1, const int range2 = 100)
{
    // was about to use rand() but read it was not thread-safe
    // and that rand() was not recommended for use in C++11 and later

    if (range1 > range2)
    {
        return RandomNumberGenerator(range2, range1);
    }
    std::random_device rd;
    std::uniform_int_distribution<int> distribution(range1, range2);
    return distribution(rd);
}
