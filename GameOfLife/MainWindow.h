#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include "Settings.h"
#include "utility.h"

class MainWindow final : public wxFrame
{
public:
    MainWindow();
    ~MainWindow() override;

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;
    MainWindow(MainWindow&&) = delete;
    MainWindow& operator=(MainWindow&&) = delete;

    void Initialize();
    void SingleCellUpdated(int x, int y);
    int GetGenerations();
    int GetLivingCells();
private:
    GameBoard _gameBoard;
    Settings _settings;
    int _generations = 0;
    int _livingCells = 0;
    wxToolBar* _toolBar;
    wxStatusBar* _statusBar;
    wxMenuItem* _showNeighborsMenuItem;
    wxMenuItem* _gridFiniteMenuItem;
    wxMenuItem* _gridToroidalMenuItem;
    wxMenuItem* _showGridMenuItem;
    wxMenuItem* _showThickGridMenuItem;
    wxMenuItem* _showHudMenuItem;
    std::unique_ptr<DrawingPanel> _drawingPanel;
    std::unique_ptr<wxTimer> _timer;
    std::string _fileSavePath;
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
    void OnFileNew(wxCommandEvent &event);
    void OnFileOpen(wxCommandEvent &event);
    void OnFileImport(wxCommandEvent &event);
    void OnFileSave(wxCommandEvent &event);
    void OnFileSaveAs(wxCommandEvent &event);
    void OnFileExit(wxCommandEvent &event);
    void OnToolbarEnter(wxCommandEvent &event);
    void OnGridFinite(wxCommandEvent &event);
    void OnGridToroidal(wxCommandEvent &event);
    void OnResetSettings(wxCommandEvent &event);
    void OnShowGridClicked(wxCommandEvent &event);
    void OnShowThickGridClicked(wxCommandEvent &event);
    void OnShowHudClicked(wxCommandEvent &event);
    void OnClose(wxCloseEvent &event);
    // Helper functions
    void ResizeGrid(int newSize);
    void NextGeneration();
    void UpdateNeighborsAndLiving();
    void UpdateStatusBar();
    int GetLivingNeighbors(int x, int y);

    wxDECLARE_EVENT_TABLE();
};
