// ReSharper disable CppClangTidyBugproneSuspiciousEnumUsage
// ReSharper disable CppClangTidyClangDiagnosticEnumEnumConversion
#include "SettingsDialog.h"

wxBEGIN_EVENT_TABLE(SettingsDialog, wxDialog)
    EVT_BUTTON(wxID_OK, SettingsDialog::OnSave)
    EVT_BUTTON(wxID_CANCEL, SettingsDialog::OnCancel)
wxEND_EVENT_TABLE()

SettingsDialog::SettingsDialog(wxWindow* parent, const wxWindowID id, const wxString& title, Settings* settings)
  : wxDialog(parent, id, title, wxDefaultPosition, wxDefaultSize), _settings(settings)
{
    const auto mainSizer = new wxBoxSizer(wxVERTICAL);

    const auto timerSizer = new wxBoxSizer(wxHORIZONTAL);
    const auto timerLabel = new wxStaticText(this, wxID_ANY, wxT("Timer Interval:"));
    _timerIntervalCtrl = new wxSpinCtrl(this, wxID_ANY);
    timerSizer->Add(timerLabel, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    timerSizer->Add(_timerIntervalCtrl, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    mainSizer->Add(timerSizer, 1, wxALL | wxEXPAND, 5);

    const auto gridSizer = new wxBoxSizer(wxHORIZONTAL);
    const auto gridLabel = new wxStaticText(this, wxID_ANY, wxT("Grid Size:"));
    _gridSizeCtrl = new wxSpinCtrl(this, wxID_ANY);
    _gridSizeCtrl->SetRange(MIN_GRID_SIZE, MAX_GRID_SIZE);
    gridSizer->Add(gridLabel, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    gridSizer->Add(_gridSizeCtrl, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    mainSizer->Add(gridSizer, 1, wxALL | wxEXPAND, 5);

    const auto livingSizer = new wxBoxSizer(wxHORIZONTAL);
    const auto livingLabel = new wxStaticText(this, wxID_ANY, wxT("Living Cell Color:"));
    _livingColorCtrl = new wxColourPickerCtrl(this, wxID_ANY);
    livingSizer->Add(livingLabel, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    livingSizer->Add(_livingColorCtrl, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    mainSizer->Add(livingSizer, 1, wxALL | wxEXPAND, 5);

    const auto deadSizer = new wxBoxSizer(wxHORIZONTAL);
    const auto deadLabel = new wxStaticText(this, wxID_ANY, wxT("Dead Cell Color:"));
    _deadColorCtrl = new wxColourPickerCtrl(this, wxID_ANY);
    deadSizer->Add(deadLabel, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    deadSizer->Add(_deadColorCtrl, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    mainSizer->Add(deadSizer, 1, wxALL | wxEXPAND, 5);

    const auto gridColorSizer = new wxBoxSizer(wxHORIZONTAL);
    const auto gridColorLabel = new wxStaticText(this, wxID_ANY, wxT("Grid Color:"));
    _gridColorCtrl = new wxColourPickerCtrl(this, wxID_ANY);
    gridColorSizer->Add(gridColorLabel, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    gridColorSizer->Add(_gridColorCtrl, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    mainSizer->Add(gridColorSizer, 1, wxALL | wxEXPAND, 5);

    const auto randomFillSizer = new wxBoxSizer(wxHORIZONTAL);
    const auto randomFillLabel = new wxStaticText(this, wxID_ANY, wxT("Random Fill Percentage:"));
    _randomFillCtrl = new wxSpinCtrl(this, wxID_ANY);
    _randomFillCtrl->SetRange(1, 100);
    randomFillSizer->Add(randomFillLabel, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    randomFillSizer->Add(_randomFillCtrl, 1, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    mainSizer->Add(randomFillSizer, 1, wxALL | wxEXPAND, 5);


    const auto buttonSizer = CreateButtonSizer(wxOK | wxCANCEL);
    mainSizer->Add(buttonSizer, 1, wxALL | wxEXPAND, 5);

    _timerIntervalCtrl->SetValue(_settings->TimerInterval);
    _gridSizeCtrl->SetValue(_settings->GridSize);
    _livingColorCtrl->SetColour(_settings->GetLivingColor());
    _deadColorCtrl->SetColour(_settings->GetDeadColor());
    _gridColorCtrl->SetColour(_settings->GetGridColor());
    _randomFillCtrl->SetValue(_settings->RandomFillPercentage);

    this->SetSizer(mainSizer);
    mainSizer->Fit(this);
}

SettingsDialog::~SettingsDialog() = default;

/**
 * @brief Handle the save event
 * @param event The event
 */
void SettingsDialog::OnSave(wxCommandEvent& event)
{
    _settings->TimerInterval = _timerIntervalCtrl->GetValue();
    _settings->GridSize = _gridSizeCtrl->GetValue();
    _settings->SetLivingColor(_livingColorCtrl->GetColour());
    _settings->SetDeadColor(_deadColorCtrl->GetColour());
    _settings->SetGridColor(_gridColorCtrl->GetColour());
    _settings->RandomFillPercentage = _randomFillCtrl->GetValue();
    _settings->SaveSettings("settings.txt");
    EndModal(wxID_OK);
}

/**
 * @brief Handle the cancel event
 * @param event The event
 */
void SettingsDialog::OnCancel(wxCommandEvent& event)
{
    EndModal(wxID_CANCEL);
}
