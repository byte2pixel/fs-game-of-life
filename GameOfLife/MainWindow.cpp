// ReSharper disable CppMemberFunctionMayBeConst - Not all functions are const because they are event handlers
#include "MainWindow.h"
#include "utility.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "SettingsDialog.h"
#include "trash.xpm"
#include "wx/numdlg.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
    EVT_SIZE(MainWindow::OnSizeChanged)
    EVT_MENU(TOOLBAR_PLAY_BTN, MainWindow::OnPlayClicked)
    EVT_MENU(TOOLBAR_PAUSE_BTN, MainWindow::OnPauseClicked)
    EVT_MENU(TOOLBAR_NEXT_BTN, MainWindow::OnNextClicked)
    EVT_MENU(TOOLBAR_CLEAR_BTN, MainWindow::OnClearClicked)
    EVT_MENU(MENU_BAR_OPTIONS_SETTINGS, MainWindow::OnSettingsClicked)
    EVT_MENU(MENU_BAR_VIEW_SHOW_NEIGHBORS, MainWindow::OnShowNeighborsClicked)
    EVT_MENU(MENU_BAR_OPTIONS_RANDOM, MainWindow::OnRandomClicked)
    EVT_MENU(MENU_BAR_OPTIONS_RANDOM_SEED, MainWindow::OnRandomSeedClicked)
    EVT_TIMER(TIMER_ID, MainWindow::OnTimerElapsed)
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    if (!_settings.LoadSettings("settings.txt"))
    {
        _settings.SaveSettings("settings.txt");
    }
    _drawingPanel = new DrawingPanel(this, _grid, _neighbors, &_settings);
    _timer = new wxTimer(this, TIMER_ID);
}

MainWindow::~MainWindow()
{
    _settings.SaveSettings("settings.txt");
    delete _drawingPanel;
    delete _timer;
}

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    wxMenuBar* menuBar = new wxMenuBar();
    wxMenu* optionsMenu = new wxMenu();
    optionsMenu->Append(MENU_BAR_OPTIONS_SETTINGS, "Settings");
    optionsMenu->Append(MENU_BAR_OPTIONS_RANDOM, "Random");
    optionsMenu->Append(MENU_BAR_OPTIONS_RANDOM_SEED, "Random Seed");
    menuBar->Append(optionsMenu, "Options");

    wxMenu* viewMenu = new wxMenu();
    _showNeighborsMenuItem = new wxMenuItem(
        viewMenu,
        MENU_BAR_VIEW_SHOW_NEIGHBORS,
        "Show Neighbors",
        "Shows how many neighbors are alive.",
        wxITEM_CHECK);
    viewMenu->Append(_showNeighborsMenuItem);
    menuBar->Append(viewMenu, "View");

    _showNeighborsMenuItem->Check(_settings.ShowNeighbors);

    SetMenuBar(menuBar);

    _toolBar = this->CreateToolBar(wxTB_TOP, wxID_ANY, "Toolbar");

    const wxBitmap playIcon(play_xpm);
    const wxBitmap pauseIcon(pause_xpm);
    const wxBitmap nextIcon(next_xpm);
    const wxBitmap trashIcon(trash_xpm);

    _toolBar->AddTool(TOOLBAR_PLAY_BTN, "Play", playIcon);
    _toolBar->AddTool(TOOLBAR_PAUSE_BTN, "Pause", pauseIcon);
    _toolBar->AddTool(TOOLBAR_NEXT_BTN, "Next", nextIcon);
    _toolBar->AddTool(TOOLBAR_CLEAR_BTN, "Clear", trashIcon);
    _toolBar->Realize();

    ResizeGrid();

    _statusBar = this->CreateStatusBar(1, wxSTB_DEFAULT_STYLE, wxID_ANY, "Status");
    UpdateStatusBar();
    this->Layout();
}

/**
 * @brief Update the UI
 */
void MainWindow::SingleCellUpdated(int x, int y)
{
    _livingCells += _grid[x][y] ? 1 : -1;
    UpdateStatusBar();
    UpdateNeighbors();
    Refresh();
}

// Event handlers

/**
 * @brief Handle the size changed event
 * @param event The event
 */
void MainWindow::OnSizeChanged(wxSizeEvent& event)
{
    _drawingPanel->SetSize(event.GetSize());
    event.Skip();
}

/**
 * @brief Play the generations
 * @param event The event
 */
void MainWindow::OnPlayClicked(wxCommandEvent& event)
{
    _timer->Start(_settings.TimerInterval);
}

/**
 * @brief Pause the generation
 * @param event The event
 */
void MainWindow::OnPauseClicked(wxCommandEvent& event)
{
    _timer->Stop();
}

/**
 * @brief Move to the next generation
 * @param event The event
 */
void MainWindow::OnNextClicked(wxCommandEvent& event)
{
    NextGeneration();
}

/**
 * @brief Clear the grid
 * @param event The event
 */
void MainWindow::OnClearClicked(wxCommandEvent& event)
{
    _generations = 0;
    _livingCells = 0;

    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            _grid[x][y] = false;
            _neighbors[x][y] = 0;
        }
    }

    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Handle the timer elapsed event
 * @param event The event
 */
void MainWindow::OnTimerElapsed(wxTimerEvent& event)
{
    NextGeneration();
}

/**
 * @brief Handle the settings clicked event
 * @param event The event
 */
void MainWindow::OnSettingsClicked(wxCommandEvent& event)
{
    SettingsDialog dialog(this, wxID_ANY, "Settings", &_settings);
    if (dialog.ShowModal() == wxID_OK)
    {
        ResizeGrid();
        Refresh();
    }
}

/**
 * @brief Handle the show neighbors clicked event
 * @param event The event
 */
void MainWindow::OnShowNeighborsClicked(wxCommandEvent& event)
{
    _settings.ShowNeighbors = _showNeighborsMenuItem->IsChecked();
    _showNeighborsMenuItem->Check(_settings.ShowNeighbors);
}

/**
 * @brief Handle the random clicked event
 * @param event The event
 */
void MainWindow::OnRandomClicked(wxCommandEvent& event)
{
    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            bool isLiving = RandomNumberGenerator() <= _settings.RandomFillPercentage;
            _grid[x][y] = isLiving;
            _livingCells += isLiving;
        }
    }
    UpdateNeighbors();
    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Handle the random seed clicked event
 * @param event The event
 */
void MainWindow::OnRandomSeedClicked(wxCommandEvent& event)
{
    _livingCells = 0;
    unsigned int seed = wxGetNumberFromUser("Enter a seed value", "Seed", "Seed", 0, 0, LONG_MAX, this);
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(0, 1);
    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            const unsigned int cellIndex = x + (y * _settings.GridSize);
            bool isLiving = distribution(generator) == 1;
            _grid[x][y] = isLiving;
            _livingCells += isLiving;
        }
    }
    UpdateNeighbors();
    UpdateStatusBar();
    Refresh();
}


// Helper functions

/**
 * @brief Resize the grid
 */
void MainWindow::ResizeGrid()
{
    _neighbors.resize(_settings.GridSize);
    _grid.resize(_settings.GridSize);
    for (int x = 0; x < _settings.GridSize; x++)
    {
        _neighbors[x].resize(_settings.GridSize);
        _grid[x].resize(_settings.GridSize, false);
    }
    _drawingPanel->SetGridSize(_settings.GridSize);
}

/**
 * @brief Move to the next generation
 */
void MainWindow::NextGeneration()
{
    Grid sandbox = _grid;
    _livingCells = 0;
    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            const int livingNeighbors = GetLivingNeighbors(x, y);
            if (_grid[x][y])
            {
                if (livingNeighbors < 2 || livingNeighbors > 3)
                {
                    sandbox[x][y] = false;
                    continue;
                }
                _livingCells++;
            }
            else
            {
                if (livingNeighbors == 3)
                {
                    sandbox[x][y] = true;
                    _livingCells++;
                }
            }
        }
    }
    UpdateNeighbors();
    _grid.swap(sandbox);
    _generations++;
    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Update the neighbors counts
 */
void MainWindow::UpdateNeighbors()
{
    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            _neighbors[x][y] = GetLivingNeighbors(x, y);
        }
    }
}


/**
 * @brief Update the status bar
 */
void MainWindow::UpdateStatusBar()
{
    _statusBar->SetStatusText(wxString::Format("Generations: %d, Living Cells: %d", _generations, _livingCells), 0);
}

/**
 * @brief Get the number of living neighbors for a given cell
 * @param x The x coordinate of the cell
 * @param y The y coordinate of the cell
 * @return The number of living neighbors
 */
int MainWindow::GetLivingNeighbors(const int x, const int y)
{
    int livingNeighbors = 0;
    // loop through the 8 neighbors, -1,-1 to 1,1
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
            {
                continue; // ignore self
            }

            const int col = x + i;
            const int row = y + j;

            if (col < 0 || col >= _settings.GridSize || row < 0 || row >= _settings.GridSize)
            {
                continue; // ignore out of bounds
            }

            if (_grid[col][row])
            {
                livingNeighbors++; // count me I am alive!
            }
        }
    }
    return livingNeighbors;
}
