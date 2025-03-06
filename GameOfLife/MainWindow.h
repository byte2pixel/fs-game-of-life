#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"

class MainWindow: public wxFrame
{
public:
    MainWindow();
    ~MainWindow() override;
    // TODO:  should really follow rule of 5
private:
    std::vector<std::vector<bool>> _grid;
    int _gridSize = 20;
    int _generations = 0;
    int _livingCells = 0;
    wxStatusBar* _statusBar;
    DrawingPanel* _drawingPanel = nullptr;
    void OnSizeChanged(wxSizeEvent &event);
    void UpdateStatusBar();
    void Initialize();

    wxDECLARE_EVENT_TABLE();
};
