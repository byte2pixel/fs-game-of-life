#pragma once
#include <wx/wx.h>


class DrawingPanel final : public wxPanel
{
public:
    DrawingPanel(wxFrame *frame);
    ~DrawingPanel();
private:
    void OnPaint(wxPaintEvent &event);
};
