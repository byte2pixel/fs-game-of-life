#include "DrawingPanel.h"

#include <wx/msgdlg.h>

#include "wx/graphics.h"
#include "wx/dcbuffer.h"


wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
    EVT_PAINT(DrawingPanel::OnCustomPaint)
    EVT_LEFT_UP(DrawingPanel::OnMouseClick)
wxEND_EVENT_TABLE()

DrawingPanel::DrawingPanel(wxFrame *frame, std::vector<std::vector<bool>>& grid) : wxPanel(frame, wxID_ANY, wxDefaultPosition, wxDefaultSize), _grid(grid)
{
    this->wxWindowBase::SetBackgroundStyle(wxBG_STYLE_PAINT);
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

    const double size = _gridSize;
    const double width = this->GetSize().GetWidth() / size;
    const double height = this->GetSize().GetHeight() / size;
    for (int i = 0; i < _gridSize; i++)
    {
        for (int j = 0; j < _gridSize; j++)
        {
            if (_grid[i][j])
            {
                gc->SetBrush(*wxBLACK);
            }
            else
            {
                gc->SetBrush(*wxWHITE);
            }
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

// ReSharper disable once CppParameterMayBeConstPtrOrRef
void DrawingPanel::OnMouseClick(wxMouseEvent &event)
{
    int mouseX, mouseY;
    event.GetPosition(&mouseX, &mouseY);
    const double width = static_cast<double>(GetSize().GetWidth()) / _gridSize;
    const double height = static_cast<double>(GetSize().GetHeight()) / _gridSize;

    int col = static_cast<int>(mouseX / width);
    int row = static_cast<int>(mouseY / height);

    if (col < _gridSize && row < _gridSize)
    {
        _grid[col][row] = !_grid[col][row];
        this->Refresh();
    }

}
