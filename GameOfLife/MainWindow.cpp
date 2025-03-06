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

// ReSharper disable once CppMemberFunctionMayBeConst (Rider does not recognize this as an event handler)
void MainWindow::OnSizeChanged(wxSizeEvent &event)
{
    _drawingPanel->OnSizeChanged(event.GetSize());
    event.Skip();
}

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

void MainWindow::OnPlayClicked(wxCommandEvent &event)
{
    _generations++;
    _livingCells = 0;
    UpdateStatusBar();
    event.Skip();
}

void MainWindow::OnPauseClicked(wxCommandEvent &event)
{
    UpdateStatusBar();
    event.Skip();
}

void MainWindow::OnNextClicked(wxCommandEvent &event)
{
    _generations++;
    _livingCells = 0;
    UpdateStatusBar();
    event.Skip();
}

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
