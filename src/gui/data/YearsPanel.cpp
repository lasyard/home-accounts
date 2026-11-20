#include <wx/log.h>

#include "YearsPanel.h"

#include "YearsGrid.h"

IMPLEMENT_DYNAMIC_CLASS(YearsPanel, HaPanel)

BEGIN_EVENT_TABLE(YearsPanel, HaPanel)
END_EVENT_TABLE()

YearsPanel::YearsPanel(wxWindow *parent) : HaGridPanel<YearsGrid, true>(parent)
{
    wxLog::AddTraceMask(TM);
    m_grid = Utils::AddSoleGrid<YearsGrid>(this);
}

YearsPanel::~YearsPanel()
{
}
