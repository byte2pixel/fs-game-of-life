#include "MainWindow.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
    EVT_SIZE(MainWindow::OnSizeChanged)
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    _statusBar = this->CreateStatusBar(1, wxSTB_DEFAULT_STYLE, wxID_ANY, "Status");
    _drawingPanel = new DrawingPanel(this, _grid);
    Initialize();
    UpdateStatusBar();
    this->Layout();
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
    _grid.resize(_gridSize);
    for (int i = 0; i < _gridSize; i++)
    {
        _grid[i].resize(_gridSize, false);
    }
    _drawingPanel->SetGridSize(_gridSize);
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
