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

    App(const App&) = delete;
    App& operator=(const App&) = delete;
    App(App&&) = delete;
    App& operator=(App&&) = delete;

    bool OnInit() override;
};
