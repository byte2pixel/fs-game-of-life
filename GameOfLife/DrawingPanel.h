#pragma once
#include <wx/wx.h>


class DrawingPanel final : public wxPanel
{
public:
    DrawingPanel(wxFrame *frame);
    ~DrawingPanel();
private:
    const int _gridSize = 15;
    void OnPaint(wxPaintEvent &event);
};
