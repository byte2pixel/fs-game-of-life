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
    DrawingPanel* _drawingPanel = nullptr;
    void OnSizeChanged(wxSizeEvent &event);
    void Initialize();

    wxDECLARE_EVENT_TABLE();
};
