#ifndef _HA_GUI_HA_GRID_PANEL_H_
#define _HA_GUI_HA_GRID_PANEL_H_

#include "HaCsvPanel.h"
#include "HaGridTemplate.h"

template <
    std::derived_from<HaTable> TABLE,
    std::derived_from<HaCsv> DOC,
    std::derived_from<HaGridTemplate<TABLE, DOC>> GRID,
    bool RO = false>
class HaGridPanel : public HaCsvPanel<DOC, RO>
{
public:
    HaGridPanel(wxWindow *parent = nullptr) : HaCsvPanel<DOC, RO>(parent), m_grid(nullptr)
    {
    }

    void ClearContents() override
    {
        m_grid->ClearGrid();
    }

    void ShowDoc() override
    {
        m_grid->InitTable(HaCsvPanel<DOC, RO>::m_csv);
    }

    bool BeforeSave() override
    {
        m_grid->SaveEditControlValue();
        return true;
    }

protected:
    GRID *m_grid;

    void SettingDocument(HaDocument *doc) override
    {
        if constexpr (RO) {
            return;
        }
        m_grid->Bind(wxEVT_MENU, &HaDocument::OnChange, doc, ID_INSERT);
        m_grid->Bind(wxEVT_MENU, &HaDocument::OnChange, doc, wxID_DELETE);
        m_grid->Bind(wxEVT_GRID_CELL_CHANGED, &HaDocument::OnChange, doc);
    }
};

#endif /* _HA_GUI_HA_GRID_PANEL_H_ */
