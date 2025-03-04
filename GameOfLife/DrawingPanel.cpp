#include "DrawingPanel.h"

#include <wx/msgdlg.h>

#include "wx/graphics.h"
#include "wx/dcbuffer.h"

DrawingPanel::DrawingPanel(wxFrame *frame) : wxPanel(frame, wxID_ANY, wxDefaultPosition, wxDefaultSize)
{
    this->wxWindowBase::SetBackgroundStyle(wxBG_STYLE_PAINT);
    this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);
}

DrawingPanel::~DrawingPanel() = default;

void DrawingPanel::OnPaint(wxPaintEvent &event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext *gc = wxGraphicsContext::Create(dc);
    if (!gc)
    {
        wxMessageBox("Error: Cannot create graphics context");
        return;
    }
    gc->SetPen(*wxBLACK); // outline in black
    gc->SetBrush(*wxWHITE); // fill in white
    gc->DrawRectangle(50, 50, 100, 100);
    delete gc;
}
