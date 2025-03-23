#pragma once
#include <crtdbg.h>
#include <fstream>
#include <random>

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
    MENU_BAR_OPTIONS_RESET_SETTINGS = 10105,

    MENU_BAR_VIEW_SHOW_NEIGHBORS = 10200,
    MENU_BAR_VIEW_SHOW_GRID = 10201,
    MENU_BAR_VIEW_GRID_FINITE = 10202,
    MENU_BAR_VIEW_GRID_TOROIDAL = 10203,
    MENU_BAR_VIEW_THICK_GRID = 10204,
    MENU_BAR_VIEW_SHOW_HUD = 10205,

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

enum GRID_DIMENSIONS : uint8_t
{
    MIN_GRID_SIZE = 10,
    MAX_GRID_SIZE = 100
};

/**
 * @brief Cell structure
 */
struct Cell
{
    bool IsAlive = false;
    int LivingNeighbors = 0;
};

typedef std::vector<std::vector<Cell>> GameBoard;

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
static GameBoard ReadCellFile(const std::string& filename)
{
    std::vector<std::string> lines;
    std::ifstream file(filename);

    if (!file.is_open())
        return {};

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty() && line[0] != '!')
            lines.push_back(line);
    }
    file.close();

    // Get dimensions and create grid
    const int height = static_cast<int>(lines.size());

    if (height == 0)
        return {};

    // find the longest line and use that as the width
    int width = 0;
    for (const auto& l : lines)
    {
        width = std::max(width, static_cast<int>(l.size()));
    }

    const int gridSize = std::max(width, height);

    GameBoard gameBoard(gridSize, std::vector<Cell>(gridSize, { false, 0 }));

    // Fill the grid with data from file
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < std::min(width, static_cast<int>(lines[y].size())); x++)
        {
            gameBoard[x][y].IsAlive = (lines[y][x] == '*' || lines[y][x] == 'O');
        }
    }

    return gameBoard;
}

/**
 * @brief Write the plain text cell file
 * @param filename The filename
 * @param gameBoard The grid to write
 */
static void WriteCellFile(const std::string& filename, const GameBoard& gameBoard)
{
    std::ofstream file(filename);
    if (!file.is_open())
        return;

    const int width = static_cast<int>(gameBoard.size());
    const int height = width > 0 ? static_cast<int>(gameBoard[0].size()) : 0;

    file << "!This gameBoard is " << width << " by " << height << '\n';

    // Write each row
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            file << (gameBoard[x][y].IsAlive ? '*' : '.');
        }
        file << '\n';
    }
    file.close();
}
