#include "App.h"

wxIMPLEMENT_APP(App);

App::App() = default;

App::~App() {
    delete _mainWindow;
}

bool App::OnInit() {
    _mainWindow = new MainWindow();
    _mainWindow->Show();
    return true;
}
