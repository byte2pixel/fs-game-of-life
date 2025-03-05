#include "MainWindow.h"

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    _drawingPanel = new DrawingPanel(this);
    this->Bind(wxEVT_SIZE, &MainWindow::OnSizeChanged, this);
}

MainWindow::~MainWindow()
{
    delete _drawingPanel;
}

// ReSharper disable once CppMemberFunctionMayBeConst (Rider does not recognize this as an event handler)
void MainWindow::OnSizeChanged(wxSizeEvent &event)
{
    _drawingPanel->ResizePanel(event.GetSize());
    event.Skip();
}
