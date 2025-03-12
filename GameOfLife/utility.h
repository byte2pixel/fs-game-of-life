#pragma once
#include <crtdbg.h>
#include <fstream>
#include <random>

typedef std::vector<std::vector<bool>> Grid;
typedef std::vector<std::vector<int>> Neighbors;

enum : uint16_t
{
    TOOLBAR_ID = 10000,
    TOOLBAR_PLAY_BTN = 10001,
    TOOLBAR_PAUSE_BTN = 10002,
    TOOLBAR_NEXT_BTN = 10003,
    TOOLBAR_CLEAR_BTN = 10004,

    MENU_BAR_OPTIONS_SETTINGS = 10100,
    MENU_BAR_OPTIONS_RANDOM = 10101,
    MENU_BAR_OPTIONS_RANDOM_SEED = 10102,
    MENU_BAR_OPTIONS_GRID_FINITE = 10103,
    MENU_BAR_OPTIONS_GRID_TOROIDAL = 10104,
    MENU_BAR_OPTIONS_RESET_SETTINGS = 10105,

    MENU_BAR_VIEW_SHOW_NEIGHBORS = 10200,

    MENU_BAR_FILE_NEW = 10300,
    MENU_BAR_FILE_OPEN = 10301,
    MENU_BAR_FILE_IMPORT = 10302,
    MENU_BAR_FILE_SAVE = 10303,
    MENU_BAR_FILE_SAVE_AS = 10304,
    MENU_BAR_FILE_EXIT = 10305,

    TIMER_ID = 10900
};

enum GRID_TYPE : uint8_t
{
    FINITE,
    TOROIDAL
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

/**
 * @brief Read the plain text cell file
 * @param filename The filename
 * @return The grid
 */
static Grid ReadCellFile(const std::string& filename)
{
    Grid grid;
    std::ifstream file(filename);
    if (file.is_open())
    {
        std::string line;
        int maxLineLength = 0;
        while (std::getline(file, line))
        {
            maxLineLength = std::max(maxLineLength, static_cast<int>(line.size()));
            if (line[0] == '!') continue;
            std::vector<bool> row;
            for (const char& c : line)
            {
                row.push_back(c == '1');
            }
            grid.push_back(row);
        }
        file.close();
        for (std::vector<bool>& row : grid)
        {
            row.resize(maxLineLength, false);
        }
    }
    return grid;
}

/**
 * @brief Write the plain text cell file
 * @param filename The filename
 * @param grid The grid to write
 */
static void WriteCellFile(const std::string& filename, const Grid& grid)
{
    std::ofstream file(filename);
    if (file.is_open())
    {
        file << "!This grid is " << grid.size() << " by " << grid.size() << '\n';
        for (const std::vector<bool>& row : grid)
        {
            for (const bool cell : row)
            {
                file << (cell ? '1' : '0');
            }
            file << '\n';
        }
        file.close();
    }
}
