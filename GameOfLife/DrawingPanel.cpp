#include "DrawingPanel.h"

#include <wx/msgdlg.h>

#include "MainWindow.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
    EVT_PAINT(DrawingPanel::OnCustomPaint)
    EVT_LEFT_UP(DrawingPanel::OnMouseClick)
wxEND_EVENT_TABLE()

DrawingPanel::DrawingPanel(wxFrame* frame, Grid& grid, Neighbors& neighbors, Settings* settings) :
    wxPanel(frame, wxID_ANY, wxDefaultPosition, wxDefaultSize), _grid(grid), _neighbors(neighbors), _settings(settings)
{
    this->wxWindowBase::SetBackgroundStyle(wxBG_STYLE_PAINT);
}

DrawingPanel::~DrawingPanel() = default;

/**
 * @brief Handle the custom paint event
 * @param event The event
 */
void DrawingPanel::OnCustomPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
    {
        wxMessageBox("Error: Cannot create graphics context");
        return;
    }

    gc->SetPen(_settings->GetGridColor());

    gc->SetFont(wxFontInfo(10), *wxRED);


    const double size = _settings->GridSize;
    const double width = GetSize().GetWidth() / size;
    const double height = GetSize().GetHeight() / size;
    for (int i = 0; i < _settings->GridSize; i++)
    {
        for (int j = 0; j < _settings->GridSize; j++)
        {
            const double x = i * width;
            const double y = j * height;
            if (_grid[i][j])
            {
                gc->SetBrush(_settings->GetLivingColor());
            }
            else
            {
                gc->SetBrush(_settings->GetDeadColor());
            }
            gc->DrawRectangle(x, y, width, height);
            if (_settings->ShowNeighbors && _neighbors[i][j] > 0)
            {
                const wxString neighborText = wxString::Format("%d", _neighbors[i][j]);
                double textWidth, textHeight;
                gc->GetTextExtent(neighborText, &textWidth, &textHeight);
                gc->DrawText(neighborText, x + (width - textWidth) / 2, y + (height - textHeight) / 2);
            }
        }
    }
    delete gc;
}

/**
 * @brief Set the grid size
 * @param gridSize The grid size
 */
void DrawingPanel::SetGridSize(const int gridSize)
{
    this->Refresh();
}

// ReSharper disable once CppMemberFunctionMayBeConst
// ReSharper disable once CppParameterMayBeConstPtrOrRef
/**
 * @brief Handle the mouse click event
 * @param event The event
 */
void DrawingPanel::OnMouseClick(wxMouseEvent& event)
{
    int mouseX, mouseY;
    event.GetPosition(&mouseX, &mouseY);
    const double width = static_cast<double>(GetSize().GetWidth()) / _settings->GridSize;
    const double height = static_cast<double>(GetSize().GetHeight()) / _settings->GridSize;

    const int col = static_cast<int>(mouseX / width);
    const int row = static_cast<int>(mouseY / height);

    if (col < _settings->GridSize && row < _settings->GridSize)
    {
        _grid[col][row] = !_grid[col][row];
        dynamic_cast<MainWindow*>(GetParent())->SingleCellUpdated(col, row);
    }
}
