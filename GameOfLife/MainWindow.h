#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"

class MainWindow: public wxFrame
{
public:
    MainWindow();
    ~MainWindow() override;
    // TODO:  should really follow rule of 5
private:
    DrawingPanel* _drawingPanel = nullptr;
    void OnSizeChanged(wxSizeEvent &event);
};
