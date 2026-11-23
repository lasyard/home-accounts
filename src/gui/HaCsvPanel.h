#ifndef _HA_GUI_HA_CSV_PANEL_H_
#define _HA_GUI_HA_CSV_PANEL_H_

#include "HaCsv.h"
#include "HaDocument.h"
#include "HaPanel.h"

template <std::derived_from<HaCsv> DOC, bool RO = false> class HaCsvPanel : public HaPanel
{
public:
    HaCsvPanel(wxWindow *parent = nullptr) : HaPanel(parent)
    {
    }

    virtual ~HaCsvPanel()
    {
        if (m_csv != nullptr) {
            delete m_csv;
        }
    }

    void OnUpdate() override
    {
        m_csv = m_doc->LoadCsvDoc<DOC>(GetSectionName(), m_ok);
        if (m_csv == nullptr) {
            std::string content;
            if (GetDefaultContent(content)) {
                m_doc->SaveSection(GetSectionName(), content);
                m_csv = m_doc->LoadCsvDoc<DOC>(GetSectionName(), m_ok);
            }
        }
        if (m_csv != nullptr) {
            ShowDoc();
        }
    }

    void SaveContents() override
    {
        if constexpr (RO) {
            return;
        }
        if (!BeforeSave()) {
            return;
        }
        std::string str;
        m_csv->Write(str);
        m_doc->SaveOrDeleteSection(GetSectionName(), str);
    }

    virtual const std::string GetSectionName() const = 0;

    virtual bool GetDefaultContent(std::string &content)
    {
        content.clear();
        return true;
    }

    virtual void ShowDoc() = 0;

    virtual bool BeforeSave()
    {
        return true;
    }

protected:
    DOC *m_csv;
};

#endif /* _HA_GUI_HA_CSV_PANEL_H_ */
