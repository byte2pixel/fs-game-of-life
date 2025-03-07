#pragma once
#include <wx/wx.h>

#include "Settings.h"
#include "utility.h"

class DrawingPanel : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame, Grid& grid, Settings* settings);
    ~DrawingPanel() override;
    // TODO:  should really follow rule of 5
    void OnSizeChanged(const wxSize& size);
    void SetGridSize(int gridSize);
private:
    Grid& _grid;
    Settings* _settings;
    void OnCustomPaint(wxPaintEvent &event);
    void OnMouseClick(wxMouseEvent &event);

    wxDECLARE_EVENT_TABLE();
};
