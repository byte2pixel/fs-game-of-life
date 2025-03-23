#pragma once
#include <wx/wx.h>

#include "Settings.h"
#include "utility.h"

class DrawingPanel final : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame, GameBoard& gameBoard, Settings* settings);
    ~DrawingPanel() override;

    DrawingPanel(const DrawingPanel&) = delete;
    DrawingPanel& operator=(const DrawingPanel&) = delete;
    DrawingPanel(DrawingPanel&&) = delete;
    DrawingPanel& operator=(DrawingPanel&&) = delete;

private:
    GameBoard& _gameBoard;
    Settings* _settings;
    void OnCustomPaint(wxPaintEvent &event);
    void OnMouseClick(wxMouseEvent &event);

    wxDECLARE_EVENT_TABLE();
};
