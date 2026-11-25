#ifndef _HA_CATEGORY_CATEGORY_PANEL_H_
#define _HA_CATEGORY_CATEGORY_PANEL_H_

#include <map>

#include <wx/treectrl.h>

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

    void ClearContents() override;

    const std::string GetSectionName() const override;
    bool GetDefaultContent(std::string &content) override;

    void ShowDoc() override;

    void OnUpdateInsert(wxUpdateUIEvent &event);
    void OnInsert(wxCommandEvent &event);
    void OnUpdateDelete(wxUpdateUIEvent &event);
    void OnDelete(wxCommandEvent &event);
    void OnEndLabelEdit(wxTreeEvent &event);

private:
    class CategoryItemData : public wxTreeItemData
    {
    public:
        CategoryItemData(record_t *record) : m_record(record)
        {
        }

        record_t *GetRecord() const
        {
            return m_record;
        }

    private:
        record_t *m_record;
    };

    wxTreeCtrl *m_tree;
    std::map<int64_t, wxTreeItemId> m_nodeMap;

    const wxTreeItemId &AppendItemToTree(record_t *record);

    bool Deletable(const wxTreeItemId &item) const
    {
        return item.IsOk() && m_tree->GetItemParent(item) != m_tree->GetRootItem() &&
               m_tree->GetChildrenCount(item) == 0;
    }
};

#endif /* _HA_CATEGORY_CATEGORY_PANEL_H_ */
