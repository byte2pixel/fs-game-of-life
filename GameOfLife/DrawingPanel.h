#pragma once
#include <wx/wx.h>

class DrawingPanel final : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame);
    ~DrawingPanel() override;
    // TODO:  should really follow rule of 5
    void ResizePanel(const wxSize& size);
private:
    const int _gridSize = 15.0;
    void PaintPanel(wxPaintEvent &event);
};
