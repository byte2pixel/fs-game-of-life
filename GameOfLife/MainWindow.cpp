#include "MainWindow.h"

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Game of Life", wxPoint(0, 0), wxSize(500, 500))
{
    _drawingPanel = new DrawingPanel(this);
}

MainWindow::~MainWindow()
{
    delete _drawingPanel;
}
