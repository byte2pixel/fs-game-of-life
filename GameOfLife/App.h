#pragma once

#include "wx/wx.h"
#include "MainWindow.h"

class App final : public wxApp
{
private:
    MainWindow* _mainWindow = nullptr;
public:
    App();
    ~App() override;
    bool OnInit() override;
};
