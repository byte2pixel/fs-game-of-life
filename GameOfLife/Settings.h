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
    bool ThickGrid = false;
    bool ShowHud = false;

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
        file.AddLine(wxString::Format(wxT("%i"), ThickGrid));
        file.AddLine(wxString::Format(wxT("%i"), ShowHud));

        file.Write();
        file.Close();
    }

    bool LoadSettings(const wxString& filename)
    {
        wxTextFile file(filename);
        if (!file.Exists() || !file.Open())
        {
            return false;
        }

        // Start with default values from struct initialization
        wxString line;

        // Grid size
        line = file.GetFirstLine();
        if (!line.IsEmpty())
            GridSize = wxAtoi(line);
        if (GridSize < MIN_GRID_SIZE)
            GridSize = MIN_GRID_SIZE;
        else if (GridSize > MAX_GRID_SIZE)
            GridSize = MAX_GRID_SIZE;

        // Timer interval
        if (file.Eof()) return true;

        line = file.GetNextLine();
        if (!line.IsEmpty())
            TimerInterval = wxAtoi(line);

        // Living cell color
        if (file.Eof()) return true;
        line = file.GetNextLine();
        LivingCellColor = ParseColorOrDefault(line, LivingCellColor);

        // Dead cell color
        if (file.Eof()) return true;
        line = file.GetNextLine();
        DeadCellColor = ParseColorOrDefault(line, DeadCellColor);

        // Grid color
        if (file.Eof()) return true;
        line = file.GetNextLine();
        GridColor = ParseColorOrDefault(line, GridColor);

        // Show neighbors
        if (file.Eof()) return true;
        line = file.GetNextLine();
        if (!line.IsEmpty())
            ShowNeighbors = wxAtoi(line);

        // Random fill percentage
        if (file.Eof()) return true;
        line = file.GetNextLine();
        if (!line.IsEmpty())
            RandomFillPercentage = wxAtoi(line);

        // Grid type
        if (file.Eof()) return true;
        line = file.GetNextLine();
        if (!line.IsEmpty()) {
            GridType = static_cast<GRID_TYPE>(wxAtoi(line));
            if (GridType > TOROIDAL)
                GridType = FINITE;
        }

        // Show grid
        if (file.Eof()) return true;
        line = file.GetNextLine();
        if (!line.IsEmpty())
            ShowGrid = wxAtoi(line);

        // Thick grid
        if (file.Eof()) return true;
        line = file.GetNextLine();
        if (!line.IsEmpty())
            ThickGrid = wxAtoi(line);

        // Hud
        if (file.Eof()) return true;
        line = file.GetNextLine();
        if (!line.IsEmpty())
            ShowHud = wxAtoi(line);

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
        ThickGrid = false;
        ShowHud = false;
    }

    static wxColour ParseColorOrDefault(const wxString& colorStr, const wxColour& defaultColor)
    {
        if (colorStr.IsEmpty())
            return defaultColor;

        unsigned char r, g, b, a;
        if (wxSscanf(colorStr, wxT("%hhu %hhu %hhu %hhu"), &r, &g, &b, &a) == 4)
            return {r, g, b, a};

        return defaultColor;
    }
};
