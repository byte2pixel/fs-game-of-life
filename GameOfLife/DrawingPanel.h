#pragma once
#include <wx/wx.h>

#include "Settings.h"
#include "utility.h"

class DrawingPanel : public wxPanel
{
public:
    explicit DrawingPanel(wxFrame *frame, GameBoard& gameBoard, Settings* settings);
    ~DrawingPanel() override;
    // TODO:  should really follow rule of 5
private:
    GameBoard& _gameBoard;
    Settings* _settings;
    void OnCustomPaint(wxPaintEvent &event);
    void OnMouseClick(wxMouseEvent &event);

    wxDECLARE_EVENT_TABLE();
};
