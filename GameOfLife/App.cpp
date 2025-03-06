#include "App.h"

wxIMPLEMENT_APP(App);

App::App() = default;

App::~App() = default;

bool App::OnInit() {
    _mainWindow = new MainWindow();
    _mainWindow->Initialize();
    _mainWindow->Show();
    return true;
}
