#pragma once
#include <wx/wx.h>


class DrawingPanel final : public wxPanel
{
public:
    DrawingPanel(wxFrame *frame);
    ~DrawingPanel();
    // TODO:  should really follow rule of 5
    void SetSize(const wxSize& size);
private:
    const int _gridSize = 15;
    void OnPaint(wxPaintEvent &event);
};
