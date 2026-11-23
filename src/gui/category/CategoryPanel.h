#ifndef _HA_CATEGORY_CATEGORY_PANEL_H_
#define _HA_CATEGORY_CATEGORY_PANEL_H_

#include "../HaCsvPanel.h"
#include "../WxUtils.h"

#include "CategoryDoc.h"

class CategoryPanel : public HaCsvPanel<CategoryDoc>
{
    DECLARE_DYNAMIC_CLASS(CategoryPanel)
    DECLARE_EVENT_TABLE()

public:
    DECLARE_TM(CategoryPanel)

    CategoryPanel(wxWindow *parent = nullptr);
    virtual ~CategoryPanel();

    const std::string GetSectionName() const override
    {
        return CATEGORY_SECTION_NAME;
    }

    bool GetDefaultContent(std::string &content) override
    {
        content = "Id,Name,Parent\n0,Ignore,0\n1,Outlay,1\n2,Income,2\n";
        return true;
    }

    void ShowDoc() override;

    void OnUpdateMenu(wxUpdateUIEvent &event);
    void OnMenu(wxCommandEvent &event);
};

#endif /* _HA_CATEGORY_CATEGORY_PANEL_H_ */
