#pragma once
#include <wx/wx.h>

class DrawingPanel final : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame);
    ~DrawingPanel() override;
    // TODO:  should really follow rule of 5
    void OnSizeChanged(const wxSize& size);
    void SetGridSize(int gridSize);
private:
    int _gridSize = 5;
    void OnCustomPaint(wxPaintEvent &event);
};
