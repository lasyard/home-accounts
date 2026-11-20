#ifndef _HA_ACCOUNTS_ACCOUNTS_PANEL_H_
#define _HA_ACCOUNTS_ACCOUNTS_PANEL_H_

#include "../HaGridPanel.h"
#include "../WxUtils.h"

#include "AccountsGrid.h"

class AccountsPanel : public HaGridPanel<AccountsGrid>
{
    DECLARE_DYNAMIC_CLASS(AccountPanel)
    DECLARE_EVENT_TABLE()

public:
    DECLARE_TM(AccountsPanel)

    AccountsPanel(wxWindow *parent = nullptr);
    virtual ~AccountsPanel();

    const std::string GetSectionName() const override
    {
        return ACCOUNTS_SECTION_NAME;
    }

    void OnUpdateMenu(wxUpdateUIEvent &event);
    void OnMenu(wxCommandEvent &event);
};

#endif /* _HA_ACCOUNTS_ACCOUNTS_PANEL_H_ */
