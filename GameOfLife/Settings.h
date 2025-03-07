#pragma once
#include <wx/wx.h>

struct Settings
{
    int GridSize = 15;
    int TimerInterval = 50;
    wxColour LivingCellColor = wxColour(128,128,128, 255);
    wxColour DeadCellColor = wxColour(255,255,255, 255);

    void SetLivingColor(const wxColour& color)
    {
        LivingCellColor = color;
    }

    void SetDeadColor(const wxColour& color)
    {
        DeadCellColor = color;
    }

    wxColour GetLivingColor() const
    {
        return LivingCellColor;
    }

    wxColour GetDeadColor()
    {
        return DeadCellColor;
    }
};
