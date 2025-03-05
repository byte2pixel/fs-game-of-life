#include "DrawingPanel.h"

#include <wx/msgdlg.h>

#include "wx/graphics.h"
#include "wx/dcbuffer.h"

DrawingPanel::DrawingPanel(wxFrame *frame) : wxPanel(frame, wxID_ANY, wxDefaultPosition, wxDefaultSize)
{
    this->wxWindowBase::SetBackgroundStyle(wxBG_STYLE_PAINT);
    this->Bind(wxEVT_PAINT, &DrawingPanel::OnCustomPaint, this);
}

DrawingPanel::~DrawingPanel() = default;

void DrawingPanel::OnCustomPaint(wxPaintEvent &event)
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

    const double size = _gridSize;
    const double width = this->GetSize().GetWidth() / size;
    const double height = this->GetSize().GetHeight() / size;
    for (int i = 0; i < _gridSize; i++)
    {
        for (int j = 0; j < _gridSize; j++)
        {
            gc->DrawRectangle(i * width, j * height, width, height);
        }
    }
    delete gc;
}

void DrawingPanel::OnSizeChanged(const wxSize &size)
{
    this->SetSize(size);
    this->Refresh();
}

void DrawingPanel::SetGridSize(const int gridSize)
{
    _gridSize = gridSize;
    this->Refresh();
}
