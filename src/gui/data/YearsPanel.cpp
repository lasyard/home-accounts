#include <wx/log.h>

#include "YearsPanel.h"

IMPLEMENT_DYNAMIC_CLASS(YearsPanel, HaPanel)

BEGIN_EVENT_TABLE(YearsPanel, HaPanel)
END_EVENT_TABLE()

YearsPanel::YearsPanel(wxWindow *parent) : HaGridPanel<YearsTable, YearsDoc, YearsGrid, true>(parent)
{
    wxLog::AddTraceMask(TM);
    m_grid = Utils::AddSoleGrid<YearsGrid>(this);
}

YearsPanel::~YearsPanel()
{
}

const std::string YearsPanel::GetSectionName() const
{
    return YEARS_SECTION_NAME;
}
