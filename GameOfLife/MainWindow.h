#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include "utility.h"

class MainWindow: public wxFrame
{
public:
    MainWindow();
    ~MainWindow() override;
    // TODO:  should really follow rule of 5
    void Initialize();
private:
    grid _grid;
    int _gridSize = 20;
    int _timerInterval = 50; // milliseconds
    int _generations = 0;
    int _livingCells = 0;
    wxToolBar* _toolBar;
    wxStatusBar* _statusBar;
    DrawingPanel* _drawingPanel = nullptr;
    wxTimer* _timer;
    void OnSizeChanged(wxSizeEvent &event);
    void OnPlayClicked(wxCommandEvent &event);
    void OnPauseClicked(wxCommandEvent &event);
    void OnNextClicked(wxCommandEvent &event);
    void OnClearClicked(wxCommandEvent &event);
    void OnTimerElapsed(wxTimerEvent &event);
    void NextGeneration();
    void UpdateStatusBar();
    int GetLivingNeighbors(int x, int y);

    wxDECLARE_EVENT_TABLE();
};
