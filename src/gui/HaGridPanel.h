#ifndef _HA_GUI_HA_GRID_PANEL_H_
#define _HA_GUI_HA_GRID_PANEL_H_

#include "HaCsv.h"
#include "HaDocument.h"
#include "HaGrid.h"
#include "HaPanel.h"

template <std::derived_from<HaGrid> G, bool RO = false> class HaGridPanel : public HaPanel
{
public:
    HaGridPanel(wxWindow *parent = nullptr) : HaPanel(parent), m_grid(nullptr)
    {
    }

    void OnUpdate() override
    {
        m_ok = m_grid->LoadDoc(m_doc, GetSectionName(), GetDefaultContent());
    }

    void SaveContents() override
    {
        if constexpr (RO) {
            return;
        }
        m_grid->SaveEditControlValue();
        HaCsv *doc = m_grid->GetTableDoc();
        wxASSERT(doc != nullptr);
        std::string str;
        doc->Write(str);
        m_doc->SaveSection(GetSectionName(), str);
    }

    void ClearContents() override
    {
        m_grid->ClearGrid();
    }

    virtual const std::string GetSectionName() const = 0;

    virtual const std::string GetDefaultContent() const
    {
        return "";
    }

protected:
    G *m_grid;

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
