#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"

class MainWindow: public wxFrame
{
public:
    MainWindow();
    ~MainWindow() override;
    // TODO:  should really follow rule of 5
    void Initialize();
private:
    std::vector<std::vector<bool>> _grid;
    int _gridSize = 20;
    int _generations = 0;
    int _livingCells = 0;
    wxToolBar* _toolBar;
    wxStatusBar* _statusBar;
    DrawingPanel* _drawingPanel = nullptr;
    void OnSizeChanged(wxSizeEvent &event);
    void OnPlayClicked(wxCommandEvent &event);
    void OnPauseClicked(wxCommandEvent &event);
    void OnNextClicked(wxCommandEvent &event);
    void OnClearClicked(wxCommandEvent &event);
    void UpdateStatusBar();
    int GetLivingNeighbors(int x, int y);

    wxDECLARE_EVENT_TABLE();
};
