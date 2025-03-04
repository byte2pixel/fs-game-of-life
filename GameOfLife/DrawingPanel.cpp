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

    gc->SetPen(*wxBLACK);
    gc->SetBrush(*wxWHITE);

    int width, height;
    this->GetSize(&width, &height);
    width /= _gridSize;
    height /= _gridSize;
    for (int i = 0; i < _gridSize; i++)
    {
        for (int j = 0; j < _gridSize; j++)
        {
            gc->DrawRectangle(i * width, j * height, width, height);
        }
    }
    delete gc;
}

void DrawingPanel::SetSize(const wxSize &size)
{
    this->wxWindowBase::SetSize(size);
    this->Refresh();
}
