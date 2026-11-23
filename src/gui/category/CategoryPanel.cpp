#include <wx/log.h>
#include <wx/sizer.h>

#include "CategoryPanel.h"

#include "../HaDefs.h"

IMPLEMENT_DYNAMIC_CLASS(CategoryPanel, HaPanel)

BEGIN_EVENT_TABLE(CategoryPanel, HaPanel)
EVT_UPDATE_UI(ID_INSERT, CategoryPanel::OnUpdateMenu)
EVT_MENU(ID_INSERT, CategoryPanel::OnMenu)
END_EVENT_TABLE()

CategoryPanel::CategoryPanel(wxWindow *parent) : HaCsvPanel<CategoryDoc>(parent)
{
    wxLog::AddTraceMask(TM);
}

CategoryPanel::~CategoryPanel()
{
}

void CategoryPanel::ShowDoc()
{
}

void CategoryPanel::OnUpdateMenu([[maybe_unused]] wxUpdateUIEvent &event)
{
}

void CategoryPanel::OnMenu([[maybe_unused]] wxCommandEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
}
