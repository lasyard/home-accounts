#include <wx/log.h>
#include <wx/sizer.h>

#include "AccountsPanel.h"

#include "../HaDefs.h"

IMPLEMENT_DYNAMIC_CLASS(AccountsPanel, HaPanel)

BEGIN_EVENT_TABLE(AccountsPanel, HaPanel)
EVT_UPDATE_UI(ID_INSERT, AccountsPanel::OnUpdateMenu)
EVT_MENU(ID_INSERT, AccountsPanel::OnMenu)
EVT_UPDATE_UI(wxID_DELETE, AccountsPanel::OnUpdateMenu)
EVT_MENU(wxID_DELETE, AccountsPanel::OnMenu)
END_EVENT_TABLE()

AccountsPanel::AccountsPanel(wxWindow *parent) : HaGridPanel<AccountsTable, AccountsDoc, AccountsGrid>(parent)
{
    wxLog::AddTraceMask(TM);
    m_grid = Utils::AddSoleGrid<AccountsGrid>(this);
}

AccountsPanel::~AccountsPanel()
{
}

const std::string AccountsPanel::GetSectionName() const
{
    return ACCOUNTS_SECTION_NAME;
}

void AccountsPanel::OnUpdateMenu(wxUpdateUIEvent &event)
{
    Utils::DelegateEvent(m_grid, event);
}

void AccountsPanel::OnMenu(wxCommandEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    Utils::DelegateEvent(m_grid, event);
}
