#ifndef _HA_GUI_HA_DOCUMENT_H_
#define _HA_GUI_HA_DOCUMENT_H_

#include <wx/docview.h>

#include "WxUtils.h"

#include "csv/date_time.h"
#include "file/Cache.h"
#include "file/Exceptions.h"

class HaView;
class DataDoc;

class HaDocument : public wxDocument
{
    DECLARE_DYNAMIC_CLASS(HaDocument)
    DECLARE_EVENT_TABLE()

public:
    DECLARE_TM(HaDocument)

    HaDocument();
    virtual ~HaDocument();

    bool OnNewDocument() override;
    bool OnCloseDocument() override;
    bool DeleteContents() override;
    bool DoOpenDocument(const wxString &fileName) override;
    bool DoSaveDocument(const wxString &fileName) override;

    void Modify(bool modified) override;

    const std::string &GetSection(const std::string &name) const;
    const std::string &GetOrCreateSection(const std::string &name);

    void SaveSection(const std::string &name, const std::string &content);
    void DeleteSection(const std::string &name);
    void SaveOrDeleteSection(const std::string &name, const std::string &content);
    void DeleteSectionPrefix(const std::string &prefix);
    void DeleteAllSections();

    auto Sections() const
    {
        return m_doc->sections();
    }

    void OnChange(wxCommandEvent &event);

    void OnUpdateMenu(wxUpdateUIEvent &event);
    void OnChangePass(wxCommandEvent &event);

    HaView *GetHaView() const;

    template <std::derived_from<HaCsv> CSV> [[nodiscard]] CSV *LoadCsvDoc(const std::string &sectionName, bool &ok)
    {
        try {
            auto &data = GetSection(sectionName);
            auto *csv = new CSV();
            ok = csv->Read(data);
            return csv;
        } catch ([[maybe_unused]] SectionNotFound &e) {
            ok = false;
            return nullptr;
        }
    }

    template <std::derived_from<HaCsv> CSV>
    [[nodiscard]] CSV *LoadCsvDocCreate(const std::string &sectionName, bool &ok)
    {
        auto &data = GetOrCreateSection(sectionName);
        auto *csv = new CSV();
        ok = csv->Read(data);
        return csv;
    }

    [[nodiscard]] DataDoc *LoadDataDoc(year_t year, bool &ok);
    void SaveDataDoc(DataDoc *doc);

private:
    static constexpr const char IV[] = APP_NAME;

    Cache *m_doc;
    wxString m_pass;

    // create a timestamped backup for fileName if needed; returns true if backup created
    bool CreateBackupIfNeeded(const wxString &fileName);
};

#endif /* _HA_GUI_HA_DOCUMENT_H_ */
