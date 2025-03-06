#pragma once
#include <wx/wx.h>

class DrawingPanel : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame, std::vector<std::vector<bool>>& grid);
    ~DrawingPanel() override;
    // TODO:  should really follow rule of 5
    void OnSizeChanged(const wxSize& size);
    void SetGridSize(int gridSize);
private:
    std::vector<std::vector<bool>>& _grid;
    int _gridSize = 5;
    void OnCustomPaint(wxPaintEvent &event);
    void OnMouseClick(wxMouseEvent &event);

    wxDECLARE_EVENT_TABLE();
};
