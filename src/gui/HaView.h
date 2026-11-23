#ifndef _HA_GUI_HA_VIEW_H_
#define _HA_GUI_HA_VIEW_H_

#include <wx/docview.h>

#include "WxUtils.h"

class wxBookCtrlEvent;
class wxNotebook;

class HaDocument;
class HaPanel;

wxDECLARE_EVENT(CLOSE_PANEL, wxNotifyEvent);

class HaView : public wxView
{
    DECLARE_DYNAMIC_CLASS(HaView)
    DECLARE_EVENT_TABLE()

public:
    DECLARE_TM(HaView)

    HaView();
    virtual ~HaView();

    bool OnCreate(wxDocument *doc, long flags) override;
    bool OnClose(bool deleteWindow) override;

    void OnUpdate(wxView *sender, wxObject *hint) override;
    void OnDraw(wxDC *dc) override;
    void OnClosingDocument() override;

    void OnUpdateMenu(wxUpdateUIEvent &event);
    void OnMenu(wxCommandEvent &event);
    void OnImport(wxCommandEvent &event);
    void OnPageChanging(wxBookCtrlEvent &event);
    void OnPageChanged(wxBookCtrlEvent &event);
    void OnClosePanel(wxNotifyEvent &event);

    void SaveContents();

    void ClosePanel(HaPanel *panel);

private:
    wxNotebook *m_book;
    HaPanel *m_importPanel;

    HaDocument *GetHaDocument() const;
    HaPanel *GetHaPanel(int sel) const;
    HaPanel *GetCurrentHaPanel() const;
};

#endif /* _HA_GUI_HA_VIEW_H_ */
