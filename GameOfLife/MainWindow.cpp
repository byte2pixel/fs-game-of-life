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
    EVT_MENU(MENU_BAR_FILE_NEW, MainWindow::OnFileNew)
    EVT_MENU(MENU_BAR_FILE_OPEN, MainWindow::OnFileOpen)
    EVT_MENU(MENU_BAR_FILE_IMPORT, MainWindow::OnFileImport)
    EVT_MENU(MENU_BAR_FILE_SAVE, MainWindow::OnFileSave)
    EVT_MENU(MENU_BAR_FILE_SAVE_AS, MainWindow::OnFileSaveAs)
    EVT_MENU(MENU_BAR_FILE_EXIT, MainWindow::OnFileExit)
    EVT_TOOL_ENTER(TOOLBAR_ID, MainWindow::OnToolbarEnter)
    EVT_MENU(MENU_BAR_OPTIONS_SETTINGS, MainWindow::OnSettingsClicked)
    EVT_MENU(MENU_BAR_VIEW_SHOW_NEIGHBORS, MainWindow::OnShowNeighborsClicked)
    EVT_MENU(MENU_BAR_OPTIONS_RANDOM, MainWindow::OnRandomClicked)
    EVT_MENU(MENU_BAR_OPTIONS_RANDOM_SEED, MainWindow::OnRandomSeedClicked)
    EVT_MENU(MENU_BAR_VIEW_GRID_FINITE, MainWindow::OnGridFinite)
    EVT_MENU(MENU_BAR_VIEW_GRID_TOROIDAL, MainWindow::OnGridToroidal)
    EVT_MENU(MENU_BAR_OPTIONS_RESET_SETTINGS, MainWindow::OnResetSettings)
    EVT_MENU(MENU_BAR_VIEW_SHOW_GRID, MainWindow::OnShowGridClicked)
    EVT_MENU(MENU_BAR_VIEW_THICK_GRID, MainWindow::OnShowThickGridClicked)
    EVT_MENU(MENU_BAR_VIEW_SHOW_HUD, MainWindow::OnShowHudClicked)
    EVT_TIMER(TIMER_ID, MainWindow::OnTimerElapsed)
    EVT_CLOSE(MainWindow::OnClose)
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    if (!_settings.LoadSettings("settings.txt"))
    {
        _settings.SaveSettings("settings.txt");
    }
    _drawingPanel = new DrawingPanel(this, _gameBoard, &_settings);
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

    wxMenu* fileMenu = new wxMenu();
    fileMenu->Append(MENU_BAR_FILE_NEW, "New");
    fileMenu->Append(MENU_BAR_FILE_OPEN, "Open");
    fileMenu->Append(MENU_BAR_FILE_IMPORT, "Import");
    fileMenu->AppendSeparator();
    fileMenu->Append(MENU_BAR_FILE_SAVE, "Save");
    fileMenu->Append(MENU_BAR_FILE_SAVE_AS, "Save As");
    fileMenu->AppendSeparator();
    fileMenu->Append(MENU_BAR_FILE_EXIT, "Exit");
    menuBar->Append(fileMenu, "File");


    wxMenu* optionsMenu = new wxMenu();
    optionsMenu->Append(MENU_BAR_OPTIONS_SETTINGS, "Settings");
    optionsMenu->Append(MENU_BAR_OPTIONS_RESET_SETTINGS, "Reset Settings");
    optionsMenu->AppendSeparator();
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
    _gridFiniteMenuItem = new wxMenuItem(
        viewMenu,
        MENU_BAR_VIEW_GRID_FINITE,
        "Finite Grid",
        "Grid is finite and has boundaries.",
        wxITEM_RADIO);
    _gridToroidalMenuItem = new wxMenuItem(
        viewMenu,
        MENU_BAR_VIEW_GRID_TOROIDAL,
        "Toroidal Grid",
        "Grid wraps around horizontally and vertically.",
        wxITEM_RADIO);
    _showGridMenuItem = new wxMenuItem(
        viewMenu,
        MENU_BAR_VIEW_SHOW_GRID,
        "Show Grid",
        "Show the grid lines.",
        wxITEM_CHECK);
    _showThickGridMenuItem = new wxMenuItem(
        viewMenu,
        MENU_BAR_VIEW_THICK_GRID,
        "Thick Grid",
        "Show the grid lines thicker.",
        wxITEM_CHECK);
    _showHudMenuItem = new wxMenuItem(
        viewMenu,
        MENU_BAR_VIEW_SHOW_HUD,
        "Show HUD",
        "Show the HUD.",
        wxITEM_CHECK);

    viewMenu->Append(_showNeighborsMenuItem);
    viewMenu->Append(_showGridMenuItem);
    viewMenu->Append(_showThickGridMenuItem);
    viewMenu->Append(_showHudMenuItem);
    viewMenu->AppendSeparator();
    viewMenu->Append(_gridFiniteMenuItem);
    viewMenu->Append(_gridToroidalMenuItem);
    menuBar->Append(viewMenu, "View");

    _showThickGridMenuItem->Check(_settings.ThickGrid);
    _showGridMenuItem->Check(_settings.ShowGrid);
    _gridFiniteMenuItem->Check(_settings.GridType == FINITE);
    _gridToroidalMenuItem->Check(_settings.GridType == TOROIDAL);
    _showNeighborsMenuItem->Check(_settings.ShowNeighbors);
    _showHudMenuItem->Check(_settings.ShowHud);

    SetMenuBar(menuBar);

    _toolBar = this->CreateToolBar(wxTB_TOP, TOOLBAR_ID, "Toolbar");

    const wxBitmap playIcon(play_xpm);
    const wxBitmap pauseIcon(pause_xpm);
    const wxBitmap nextIcon(next_xpm);
    const wxBitmap trashIcon(trash_xpm);

    _toolBar->AddTool(TOOLBAR_PLAY_BTN, "Play", playIcon, "Play the generations");
    _toolBar->AddTool(TOOLBAR_PAUSE_BTN, "Pause", pauseIcon, "Pause the generations");
    _toolBar->AddTool(TOOLBAR_NEXT_BTN, "Next", nextIcon, "Move to the next generation");
    _toolBar->AddTool(TOOLBAR_CLEAR_BTN, "Clear", trashIcon, "Clear the grid");
    _toolBar->Realize();

    ResizeGrid(_settings.GridSize);

    _statusBar = this->CreateStatusBar(1, wxSTB_DEFAULT_STYLE, wxID_ANY, "Status");
    UpdateStatusBar();
    this->Layout();
}

/**
 * @brief Update the UI
 */
void MainWindow::SingleCellUpdated(int x, int y)
{
    _livingCells += _gameBoard[x][y].IsAlive ? 1 : -1;
    UpdateStatusBar();
    UpdateNeighborsAndLiving();
    Refresh();
}

/**
 * @brief Get the number of generations
 * @returns The number of generations
 */
int MainWindow::GetGenerations()
{
    return _generations;
}

/**
 * @brief Get the number of living cells
 * @returns The number of living cells
 */
int MainWindow::GetLivingCells()
{
    return _livingCells;
}


// Event handlers

/**
 * @brief Handle the size changed event
 * @param event The event
 */
void MainWindow::OnSizeChanged(wxSizeEvent& event)
{
    _drawingPanel->SetSize(event.GetSize());
    Refresh();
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
    _timer->Stop();
    NextGeneration();
}

/**
 * @brief Clear the grid
 * @param event The event
 */
void MainWindow::OnClearClicked(wxCommandEvent& event)
{
    _timer->Stop();

    _generations = 0;
    _livingCells = 0;

    for (int x = 0; x < _gameBoard.size(); x++)
    {
        for (int y = 0; y < _gameBoard.size(); y++)
        {
            _gameBoard[x][y].IsAlive = false;
            _gameBoard[x][y].LivingNeighbors = 0;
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
        ResizeGrid(_settings.GridSize);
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
    Refresh();
}

/**
 * @brief Handle the random clicked event
 * @param event The event
 */
void MainWindow::OnRandomClicked(wxCommandEvent& event)
{
    ResizeGrid(_settings.GridSize);
    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            bool isLiving = RandomNumberGenerator() <= _settings.RandomFillPercentage;
            _gameBoard[x][y].IsAlive = isLiving;
            _livingCells += isLiving;
        }
    }
    UpdateNeighborsAndLiving();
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
    ResizeGrid(_settings.GridSize);
    for (int x = 0; x < _settings.GridSize; x++)
    {
        for (int y = 0; y < _settings.GridSize; y++)
        {
            const unsigned int cellIndex = x + (y * _settings.GridSize);
            bool isLiving = distribution(generator) == 1;
            _gameBoard[x][y].IsAlive = isLiving;
            _livingCells += isLiving;
        }
    }
    UpdateNeighborsAndLiving();
    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Handle the new file event
 * @param event The event
 */
void MainWindow::OnFileNew(wxCommandEvent& event)
{
    OnClearClicked(event);
    _fileSavePath.clear();
}

/**
 * @brief Handle the open file event
 * @param event The event
 */
void MainWindow::OnFileOpen(wxCommandEvent& event)
{
    wxFileDialog openFileDialog(this, "Open File", "", "", "Cell files (*.cells)|*.cells", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (openFileDialog.ShowModal() == wxID_OK)
    {
        std::string filename = openFileDialog.GetPath().ToStdString();
        GameBoard newGameBoard = ReadCellFile(filename);
        _gameBoard = newGameBoard;
        ResizeGrid(newGameBoard.size());
        UpdateNeighborsAndLiving();
        UpdateStatusBar();
        Refresh();
    }
}

/**
 * @brief Handle the import file event
 * @param event The event
 */
void MainWindow::OnFileImport(wxCommandEvent& event)
{
    wxFileDialog importFileDialog(this, "Import File", "", "", "Cell files (*.cells)|*.cells", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (importFileDialog.ShowModal() == wxID_OK)
    {
        std::string filename = importFileDialog.GetPath().ToStdString();
        GameBoard newGameBoard = ReadCellFile(filename);
        for (int x = 0; x < newGameBoard.size(); x++)
        {
            for (int y = 0; y < newGameBoard.size(); y++)
            {
                if (x < _gameBoard.size() && y < _gameBoard.size())
                {
                    _gameBoard[x][y] = newGameBoard[x][y];
                }
                else
                {
                    break;
                }
            }
        }
        UpdateNeighborsAndLiving();
        UpdateStatusBar();
        Refresh();
    }
}

/**
 * @brief Handle the open file event
 * @param event The event
 */
void MainWindow::OnFileSave(wxCommandEvent& event)
{
    if (_fileSavePath.empty())
    {
        OnFileSaveAs(event);
    }
    else
    {
        WriteCellFile(_fileSavePath, _gameBoard);
    }
}

/**
 * @brief Handle the import file event
 * @param event The event
 */
void MainWindow::OnFileSaveAs(wxCommandEvent& event)
{
    wxFileDialog saveFileDialog(this, "Save File", "", "", "Cell files (*.cells)|*.cells", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
    if (saveFileDialog.ShowModal() == wxID_OK)
    {
        _fileSavePath = saveFileDialog.GetPath().ToStdString();
        WriteCellFile(_fileSavePath, _gameBoard);
    }
}


/**
 * @brief Handle the exit event
 * @param event The event
 */
void MainWindow::OnFileExit(wxCommandEvent& event)
{
    Close();
}

/**
 * @brief Handle the toolbar enter event
 * @param event The event
 */
void MainWindow::OnToolbarEnter(wxCommandEvent& event)
{
    // this fixes a bug where the status bar text reverts back
    // to the text before the mouse entered the toolbar
    if (event.GetInt() == -1)
    {
        UpdateStatusBar();
    }
}

/**
 * @brief Handle the finite grid event
 * @param event The event
 */
void MainWindow::OnGridFinite(wxCommandEvent& event)
{
    _settings.GridType = FINITE;
    UpdateNeighborsAndLiving();
    Refresh();
}

/**
 * @brief Handle the toroidal grid event
 * @param event The event
 */
void MainWindow::OnGridToroidal(wxCommandEvent& event)
{
    _settings.GridType = TOROIDAL;
    UpdateNeighborsAndLiving();
    Refresh();
}

/**
 * @brief Handle the reset settings event
 * @param event The event
 */
void MainWindow::OnResetSettings(wxCommandEvent& event)
{
    _settings.ResetSettings();
    _settings.SaveSettings("settings.txt");
    _showNeighborsMenuItem->Check(false);
    _gridFiniteMenuItem->Check(true);
    _showGridMenuItem->Check(true);
    _showThickGridMenuItem->Check(false);
    _showHudMenuItem->Check(false);
    ResizeGrid(_settings.GridSize);
    UpdateNeighborsAndLiving();
    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Handle the show grid clicked event
 * @param event The event
 */
void MainWindow::OnShowGridClicked(wxCommandEvent& event)
{
    _settings.ShowGrid = event.IsChecked();
    Refresh();
}

/**
 * @brief Handle the show thick grid clicked event
 * @param event The event
 */
void MainWindow::OnShowThickGridClicked(wxCommandEvent& event)
{
    _settings.ThickGrid = event.IsChecked();
    Refresh();
}

/**
 * @brief Handle the show hud clicked event
 * @param event The event
 */
void MainWindow::OnShowHudClicked(wxCommandEvent& event)
{
    _settings.ShowHud = event.IsChecked();
    Refresh();
}

/**
 * @brief Handle the close event
 * @param event The event
 */
void MainWindow::OnClose(wxCloseEvent& event)
{
    _timer->Stop();
    event.Skip();
}


// Helper functions

/**
 * @brief Resize the grid
 */
void MainWindow::ResizeGrid(int newSize)
{
    _gameBoard.resize(newSize);
    for (int x = 0; x < newSize; x++)
    {
        _gameBoard[x].resize(newSize, { false, 0 });
    }
}

/**
 * @brief Move to the next generation
 */
void MainWindow::NextGeneration()
{
    GameBoard sandbox = _gameBoard;
    int size = _gameBoard.size();
    for (int x = 0; x < size; x++)
    {
        for (int y = 0; y < size; y++)
        {
            const int livingNeighbors = GetLivingNeighbors(x, y);
            if (_gameBoard[x][y].IsAlive)
            {
                if (livingNeighbors < 2 || livingNeighbors > 3)
                {
                    sandbox[x][y].IsAlive = false;
                    continue;
                }
            }
            else
            {
                if (livingNeighbors == 3)
                {
                    sandbox[x][y].IsAlive = true;
                }
            }
        }
    }
    _gameBoard.swap(sandbox);
    _generations++;
    UpdateNeighborsAndLiving();
    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Update the neighbors and living cells
 */
void MainWindow::UpdateNeighborsAndLiving()
{
    _livingCells = 0;
    for (int x = 0; x < _gameBoard.size(); x++)
    {
        for (int y = 0; y < _gameBoard.size(); y++)
        {
            _gameBoard[x][y].LivingNeighbors = GetLivingNeighbors(x, y);
            if (_gameBoard[x][y].IsAlive)
            {
                _livingCells++;
            }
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

            int col = x + i;
            int row = y + j;

            if (_settings.GridType == FINITE)
            {
                if (col < 0 || col >= _gameBoard.size() || row < 0 || row >= _gameBoard.size())
                {
                    continue; // ignore out of bounds
                }
            }
            else
            {
                // adjust for toroidal grid
                col = (col + _gameBoard.size()) % _gameBoard.size();
                row = (row + _gameBoard.size()) % _gameBoard.size();
            }

            if (_gameBoard[col][row].IsAlive)
            {
                livingNeighbors++; // count me I am alive!
            }
        }
    }
    return livingNeighbors;
}
