#include "DrawingPanel.h"

#include <wx/msgdlg.h>

#include "MainWindow.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
    EVT_PAINT(DrawingPanel::OnCustomPaint)
    EVT_LEFT_UP(DrawingPanel::OnMouseClick)
wxEND_EVENT_TABLE()

DrawingPanel::DrawingPanel(wxFrame* frame, GameBoard& gameBoard, Settings* settings) :
    wxPanel(frame, wxID_ANY, wxDefaultPosition, wxDefaultSize), _gameBoard(gameBoard), _settings(settings)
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

    gc->SetPen(
        _settings->ShowGrid
            ? wxPen(_settings->GetGridColor(), 1)
            : *wxTRANSPARENT_PEN
    );


    gc->SetFont(wxFontInfo(12), *wxRED);

    const int size = static_cast<int>(_gameBoard.size());
    const int totalWidth = GetSize().GetWidth();
    const int totalHeight = GetSize().GetHeight();
    const int baseWidth = totalWidth / size;
    const int baseHeight = totalHeight / size;
    const int extraWidth = totalWidth % size;
    const int extraHeight = totalHeight % size;

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            // make it pixel perfect
            const int x = i * baseWidth + std::min(i, extraWidth);
            const int y = j * baseHeight + std::min(j, extraHeight);
            const int rectWidth = baseWidth + (i < extraWidth ? 1 : 0);
            const int rectHeight = baseHeight + (j < extraHeight ? 1 : 0);

            if (_gameBoard[i][j].IsAlive)
            {
                gc->SetBrush(_settings->GetLivingColor());
            }
            else
            {
                gc->SetBrush(_settings->GetDeadColor());
            }
            gc->DrawRectangle(x, y, rectWidth, rectHeight);
            if (_settings->ShowNeighbors && _gameBoard[i][j].LivingNeighbors > 0)
            {
                const wxString neighborText = wxString::Format("%d", _gameBoard[i][j].LivingNeighbors);
                double textWidth, textHeight;
                gc->GetTextExtent(neighborText, &textWidth, &textHeight);
                gc->DrawText(neighborText, x + (rectWidth - textWidth) / 2, y + (rectHeight - textHeight) / 2);
            }
        }
    }
    if (_settings->ThickGrid)
    {
        const wxPen thickPen(_settings->GetGridColor(), 2);
        gc->SetPen(thickPen);
        for (int i = 0; i <= size; i += 10)
        {
            const int x = i * baseWidth + std::min(i, extraWidth);
            const int y = i * baseHeight + std::min(i, extraHeight);
            gc->StrokeLine(x, 0, x, totalHeight);
            gc->StrokeLine(0, y, totalWidth, y);
        }
    }

    if (_settings->ShowHud)
    {
        const auto mainWindow = dynamic_cast<MainWindow*>(GetParent());

        gc->SetFont(wxFontInfo(16), *wxRED);
        const wxString hudText = wxString::Format(
            "Generations: %d\nLiving Cells: %d\nGrid Type: %s\nGrid Size: %d x %d",
            mainWindow->GetGenerations(),
            mainWindow->GetLivingCells(),
            _settings->GridType ? "Toroidal" : "Finite",
            size,
            size
            );
        double textWidth, textHeight;
        gc->GetTextExtent(hudText, &textWidth, &textHeight);
        gc->DrawText(hudText, 10, totalHeight - textHeight - 10);
    }
    delete gc;
}

// ReSharper disable once CppMemberFunctionMayBeConst
// ReSharper disable once CppParameterMayBeConstPtrOrRef
/**
 * @brief Handle the mouse click event
 * @param event The event
 */
void DrawingPanel::OnMouseClick(wxMouseEvent& event)
{
    // had to update this on click to handle the pixel perfect grid
    // calculations in the paint event
    int mouseX, mouseY;
    event.GetPosition(&mouseX, &mouseY);

    const int size = static_cast<int>(_gameBoard.size());
    const int totalWidth = GetSize().GetWidth();
    const int totalHeight = GetSize().GetHeight();
    const int baseWidth = totalWidth / size;
    const int baseHeight = totalHeight / size;
    const int extraWidth = totalWidth % size;
    const int extraHeight = totalHeight % size;

    int col = -1, row = -1;
    int accumulatedWidth = 0;

    for (int i = 0; i < size; i++) {
        const int cellWidth = baseWidth + (i < extraWidth ? 1 : 0);
        accumulatedWidth += cellWidth;

        if (mouseX < accumulatedWidth) {
            col = i;
            break;
        }
    }

    int accumulatedHeight = 0;
    for (int j = 0; j < size; j++) {
        const int cellHeight = baseHeight + (j < extraHeight ? 1 : 0);
        accumulatedHeight += cellHeight;

        if (mouseY < accumulatedHeight) {
            row = j;
            break;
        }
    }

    if (col >= 0 && col < size && row >= 0 && row < size) {
        _gameBoard[col][row].IsAlive = !_gameBoard[col][row].IsAlive;
        dynamic_cast<MainWindow*>(GetParent())->SingleCellUpdated(col, row);
    }
}
