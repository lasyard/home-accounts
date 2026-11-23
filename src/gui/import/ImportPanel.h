#ifndef _HA_IMPORT_IMPORT_PANEL_H_
#define _HA_IMPORT_IMPORT_PANEL_H_

#include "../HaGridPanel.h"
#include "../WxUtils.h"

#include "ImportGrid.h"

class wxGridEvent;
class wxCommandEvent;

class ImportPanel : public HaGridPanel<ImportTable, ImportDoc, ImportGrid, true>
{
    DECLARE_DYNAMIC_CLASS(ImportPanel)
    DECLARE_EVENT_TABLE()

public:
    DECLARE_TM(ImportPanel)

    ImportPanel(wxWindow *parent = nullptr);
    virtual ~ImportPanel();

    const std::string GetSectionName() const override;
    bool GetDefaultContent(std::string &content) override;

private:
    void OnMerge(wxCommandEvent &event);
    void OnReject(wxCommandEvent &event);
};

#endif /* _HA_IMPORT_IMPORT_PANEL_H_ */
