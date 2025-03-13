#pragma once
#include <wx/wx.h>
#include <wx/textfile.h>

#include "utility.h"

struct Settings
{
    int GridSize = 15;
    int TimerInterval = 50;
    wxColour LivingCellColor = wxColour(128, 128, 128, 255);
    wxColour DeadCellColor = wxColour(255, 255, 255, 255);
    wxColour GridColor = wxColour(55, 55, 55, 255);
    bool ShowNeighbors = false;
    int RandomFillPercentage = 25;
    GRID_TYPE GridType = FINITE;
    bool ShowGrid = true;

    void SetLivingColor(const wxColour& color)
    {
        LivingCellColor = color;
    }

    void SetDeadColor(const wxColour& color)
    {
        DeadCellColor = color;
    }

    void SetGridColor(const wxColour& color)
    {
        GridColor = color;
    }

    wxColour GetLivingColor() const
    {
        return LivingCellColor;
    }

    wxColour GetDeadColor()
    {
        return DeadCellColor;
    }

    wxColour GetGridColor()
    {
        return GridColor;
    }

    static wxString WriteColor(const wxColor &color)
    {
        return wxString::Format(wxT("%hhu %hhu %hhu %hhu"),
                                color.Red(),
                                color.Green(),
                                color.Blue(),
                                color.Alpha());
    }

    void SaveSettings(const wxString& filename) const
    {
        wxTextFile file(filename);
        if (!file.Exists())
        {
            file.Create();
        }
        if (!file.Open())
        {
            return;
        }

        file.Clear();

        file.AddLine(wxString::Format(wxT("%i"), GridSize));
        file.AddLine(wxString::Format(wxT("%i"), TimerInterval));
        file.AddLine(WriteColor(LivingCellColor));
        file.AddLine(WriteColor(DeadCellColor));
        file.AddLine(WriteColor(GridColor));
        file.AddLine(wxString::Format(wxT("%i"), ShowNeighbors));
        file.AddLine(wxString::Format(wxT("%i"), RandomFillPercentage));
        file.AddLine(wxString::Format(wxT("%i"), GridType));
        file.AddLine(wxString::Format(wxT("%i"), ShowGrid));

        file.Write();
        file.Close();
    }

    bool LoadSettings(const wxString& filename)
    {
        wxTextFile file(filename);
        if (!file.Exists())
        {
            return false;
        }
        if (!file.Open())
        {
            return false;
        }

        GridSize = wxAtoi(file.GetFirstLine());
        TimerInterval = wxAtoi(file.GetNextLine());

        // Load colors
        unsigned char r, g, b, a;
        const wxString livingColor = file.GetNextLine();
        wxSscanf(livingColor, wxT("%hhu %hhu %hhu %hhu"), &r, &g, &b, &a) == 4
            ? LivingCellColor = wxColour(r, g, b, a)
            : LivingCellColor = wxColour(128, 128, 128, 255);

        const wxString deadColor = file.GetNextLine();
        wxSscanf(deadColor, wxT("%hhu %hhu %hhu %hhu"), &r, &g, &b, &a) == 4
            ? DeadCellColor = wxColour(r, g, b, a)
            : DeadCellColor = wxColour(255, 255, 255, 255);

        const wxString gridColor = file.GetNextLine();
        wxSscanf(gridColor, wxT("%hhu %hhu %hhu %hhu"), &r, &g, &b, &a) == 4
            ? GridColor = wxColour(r, g, b, a)
            : GridColor = wxColour(55, 55, 55, 255);

        ShowNeighbors = wxAtoi(file.GetNextLine());
        RandomFillPercentage = wxAtoi(file.GetNextLine());
        GridType = static_cast<GRID_TYPE>(wxAtoi(file.GetNextLine()));
        if (GridType > TOROIDAL)
        {
            GridType = FINITE;
        }
        const auto nextLine = file.GetNextLine();
        ShowGrid = nextLine.empty() ? true : wxAtoi(nextLine);

        return true;
    }

    void ResetSettings()
    {
        GridSize = 15;
        TimerInterval = 50;
        LivingCellColor = wxColour(128, 128, 128, 255);
        DeadCellColor = wxColour(255, 255, 255, 255);
        GridColor = wxColour(55, 55, 55, 255);
        ShowNeighbors = false;
        RandomFillPercentage = 25;
        GridType = FINITE;
        ShowGrid = true;
    }
};
