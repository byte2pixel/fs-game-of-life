// ReSharper disable CppMemberFunctionMayBeConst - Not all functions are const because they are event handlers
#include "MainWindow.h"
#include "utility.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "SettingsDialog.h"
#include "trash.xpm"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
    EVT_SIZE(MainWindow::OnSizeChanged)
    EVT_MENU(TOOLBAR_PLAY_BTN, MainWindow::OnPlayClicked)
    EVT_MENU(TOOLBAR_PAUSE_BTN, MainWindow::OnPauseClicked)
    EVT_MENU(TOOLBAR_NEXT_BTN, MainWindow::OnNextClicked)
    EVT_MENU(TOOLBAR_CLEAR_BTN, MainWindow::OnClearClicked)
    EVT_MENU(wxID_PREFERENCES, MainWindow::OnSettingsClicked)
    EVT_TIMER(TIMER_ID, MainWindow::OnTimerElapsed)
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    if (!_settings.LoadSettings("settings.txt"))
    {
        _settings.SaveSettings("settings.txt");
    }
    _drawingPanel = new DrawingPanel(this, _grid, &_settings);
    _timer = new wxTimer(this, TIMER_ID);
}

MainWindow::~MainWindow()
{
    _settings.SaveSettings("settings.txt");
    delete _drawingPanel;
    delete _timer;
}

/**
 * @brief Handle the size changed event
 * @param event The event
 */
void MainWindow::OnSizeChanged(wxSizeEvent &event)
{
    _drawingPanel->SetSize(event.GetSize());
    event.Skip();
}

/**
 * @brief Resize the grid
 */
void MainWindow::ResizeGrid()
{
    _grid.resize(_settings.GridSize);
    for (int i = 0; i < _settings.GridSize; i++)
    {
        _grid[i].resize(_settings.GridSize, false);
    }
    _drawingPanel->SetGridSize(_settings.GridSize);
}

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    wxMenuBar* menuBar = new wxMenuBar();
    wxMenu* optionsMenu = new wxMenu();
    optionsMenu->Append(wxID_PREFERENCES, "Settings");
    menuBar->Append(optionsMenu, "Options");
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
 * @brief Update the status bar
 */
void MainWindow::UpdateStatusBar()
{
    _statusBar->SetStatusText(wxString::Format("Generations: %d, Living Cells: %d", _generations, _livingCells), 0);
}

/**
 * @brief Play the generations
 * @param event The event
 */
void MainWindow::OnPlayClicked(wxCommandEvent &event)
{
    _timer->Start(_settings.TimerInterval);
}

/**
 * @brief Pause the generation
 * @param event The event
 */
void MainWindow::OnPauseClicked(wxCommandEvent &event)
{
    _timer->Stop();
}

/**
 * @brief Move to the next generation
 * @param event The event
 */
void MainWindow::OnNextClicked(wxCommandEvent &event)
{
    NextGeneration();
}

/**
 * @brief Clear the grid
 * @param event The event
 */
void MainWindow::OnClearClicked(wxCommandEvent &event)
{
    _generations = 0;
    _livingCells = 0;

    for (int i = 0; i < _settings.GridSize; i++)
    {
        for (int j = 0; j < _settings.GridSize; j++)
        {
            _grid[i][j] = false;
        }
    }

    UpdateStatusBar();
    Refresh();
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
                continue;  // ignore self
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

/**
 * @brief Move to the next generation
 */
void MainWindow::NextGeneration()
{
    Grid sandbox = _grid;
    _livingCells = 0;
    for (int i = 0; i < _settings.GridSize; i++)
    {
        for (int j = 0; j < _settings.GridSize; j++)
        {
            const int livingNeighbors = GetLivingNeighbors(i, j);
            if (_grid[i][j])
            {
                if (livingNeighbors < 2 || livingNeighbors > 3)
                {
                    sandbox[i][j] = false;
                    continue;
                }
                _livingCells++;
            }
            else
            {
                if (livingNeighbors == 3)
                {
                    sandbox[i][j] = true;
                    _livingCells++;
                }
            }
        }
    }
    _grid.swap(sandbox);
    _generations++;
    UpdateStatusBar();
    Refresh();
}

/**
 * @brief Handle the timer elapsed event
 * @param event The event
 */
void MainWindow::OnTimerElapsed(wxTimerEvent &event)
{
    NextGeneration();
}

/**
 * @brief Handle the settings clicked event
 * @param event The event
 */
void MainWindow::OnSettingsClicked(wxCommandEvent &event)
{
    SettingsDialog dialog(this, wxID_ANY, "Settings", &_settings);
    if (dialog.ShowModal() == wxID_OK)
    {
        ResizeGrid();
        Refresh();
    }
}
