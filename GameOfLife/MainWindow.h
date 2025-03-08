#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include "Settings.h"
#include "utility.h"

class MainWindow: public wxFrame
{
public:
    MainWindow();
    ~MainWindow() override;
    // TODO:  should really follow rule of 5
    void Initialize();
    void SingleCellUpdated(int x, int y);
private:
    Grid _grid;
    Neighbors _neighbors;
    Settings _settings;
    int _generations = 0;
    int _livingCells = 0;
    wxToolBar* _toolBar;
    wxStatusBar* _statusBar;
    wxMenuItem* _showNeighborsMenuItem;
    DrawingPanel* _drawingPanel = nullptr;
    wxTimer* _timer;
    // Event handlers
    void OnSizeChanged(wxSizeEvent &event);
    void OnPlayClicked(wxCommandEvent &event);
    void OnPauseClicked(wxCommandEvent &event);
    void OnNextClicked(wxCommandEvent &event);
    void OnClearClicked(wxCommandEvent &event);
    void OnTimerElapsed(wxTimerEvent &event);
    void OnSettingsClicked(wxCommandEvent &event);
    void OnShowNeighborsClicked(wxCommandEvent &event);
    void OnRandomClicked(wxCommandEvent &event);
    void OnRandomSeedClicked(wxCommandEvent &event);
    // Helper functions
    void ResizeGrid();
    void NextGeneration();
    void UpdateNeighbors();
    void UpdateStatusBar();
    int GetLivingNeighbors(int x, int y);

    wxDECLARE_EVENT_TABLE();
};
