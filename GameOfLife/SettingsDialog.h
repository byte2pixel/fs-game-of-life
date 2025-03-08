#pragma once
#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <wx/clrpicker.h>

#include "Settings.h"

class SettingsDialog : public wxDialog
{
public:
    SettingsDialog(wxWindow* parent, wxWindowID id, const wxString& title, Settings* settings);
    ~SettingsDialog() override;
private:
    Settings* _settings;
    wxSpinCtrl* _gridSizeCtrl;
    wxSpinCtrl* _timerIntervalCtrl;
    wxColourPickerCtrl* _livingColorCtrl;
    wxColourPickerCtrl* _deadColorCtrl;
    wxColourPickerCtrl* _gridColorCtrl;
    wxSpinCtrl* _randomFillCtrl;

    void OnSave(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);

    wxDECLARE_EVENT_TABLE();
};
