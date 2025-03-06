#pragma once
#include <wx/wx.h>
#include "utility.h"

class DrawingPanel : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame, grid& grid);
    ~DrawingPanel() override;
    // TODO:  should really follow rule of 5
    void OnSizeChanged(const wxSize& size);
    void SetGridSize(int gridSize);
private:
    grid& _grid;
    int _gridSize = 5;
    void OnCustomPaint(wxPaintEvent &event);
    void OnMouseClick(wxMouseEvent &event);

    wxDECLARE_EVENT_TABLE();
};
