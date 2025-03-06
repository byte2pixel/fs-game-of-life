#include "MainWindow.h"
#include "IDs.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
    EVT_SIZE(MainWindow::OnSizeChanged)
    EVT_MENU(TOOLBAR_PLAY_BTN, MainWindow::OnPlayClicked)
    EVT_MENU(TOOLBAR_PAUSE_BTN, MainWindow::OnPauseClicked)
    EVT_MENU(TOOLBAR_NEXT_BTN, MainWindow::OnNextClicked)
    EVT_MENU(TOOLBAR_CLEAR_BTN, MainWindow::OnClearClicked)
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    _drawingPanel = new DrawingPanel(this, _grid);
}

MainWindow::~MainWindow()
{
    delete _drawingPanel;
}

/**
 * Handle the size changed event
 * @param event The event
 */
// ReSharper disable once CppMemberFunctionMayBeConst (Rider does not recognize this as an event handler)
void MainWindow::OnSizeChanged(wxSizeEvent &event)
{
    _drawingPanel->OnSizeChanged(event.GetSize());
    event.Skip();
}

/**
 * Initialize the main window and its components
 */
void MainWindow::Initialize()
{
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

    _grid.resize(_gridSize);
    for (int i = 0; i < _gridSize; i++)
    {
        _grid[i].resize(_gridSize, false);
    }
    _drawingPanel->SetGridSize(_gridSize);

    _statusBar = this->CreateStatusBar(1, wxSTB_DEFAULT_STYLE, wxID_ANY, "Status");
    UpdateStatusBar();
    this->Layout();
}

/**
 * Update the status bar
 */
void MainWindow::UpdateStatusBar()
{
    for (int i = 0; i < _gridSize; i++)
    {
        for (int j = 0; j < _gridSize; j++)
        {
            if (_grid[i][j])
            {
                _livingCells++;
            }
        }
    }
    _statusBar->SetStatusText(wxString::Format("Generations: %d, Living Cells: %d", _generations, _livingCells), 0);
}

/**
 * Play the generations
 * @param event The event
 */
void MainWindow::OnPlayClicked(wxCommandEvent &event)
{
    _generations++;
    _livingCells = 0;
    UpdateStatusBar();
    event.Skip();
}

/**
 * Pause the generation
 * @param event The event
 */
void MainWindow::OnPauseClicked(wxCommandEvent &event)
{
    UpdateStatusBar();
    event.Skip();
}

/**
 * Move to the next generation
 * @param event The event
 */
void MainWindow::OnNextClicked(wxCommandEvent &event)
{
    _generations++;
    _livingCells = 0;
    UpdateStatusBar();
    event.Skip();
}

/**
 * Clear the grid
 * @param event The event
 */
void MainWindow::OnClearClicked(wxCommandEvent &event)
{
    _generations = 0;
    _livingCells = 0;

    for (int i = 0; i < _gridSize; i++)
    {
        for (int j = 0; j < _gridSize; j++)
        {
            _grid[i][j] = false;
        }
    }

    UpdateStatusBar();
    Refresh();
    event.Skip();
}

/**
 * Get the number of living neighbors for a given cell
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

            if (col < 0 || col >= _gridSize || row < 0 || row >= _gridSize)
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
