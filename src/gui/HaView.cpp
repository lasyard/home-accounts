#include <wx/notebook.h>

#include "HaView.h"

#include "HaApp.h"
#include "HaDocument.h"
#include "HaMainFrame.h"

#include "accounts/AccountsPanel.h"
#include "category/CategoryPanel.h"
#include "data/DataPanel.h"
#include "data/YearsPanel.h"
#include "import/ImportPanel.h"
#include "raw/RawPanel.h"

wxDEFINE_EVENT(CLOSE_PANEL, wxNotifyEvent);

IMPLEMENT_DYNAMIC_CLASS(HaView, wxView)

BEGIN_EVENT_TABLE(HaView, wxView)
EVT_UPDATE_UI(ID_INSERT, HaView::OnUpdateMenu)
EVT_MENU(ID_INSERT, HaView::OnMenu)
EVT_UPDATE_UI(wxID_DELETE, HaView::OnUpdateMenu)
EVT_MENU(wxID_DELETE, HaView::OnMenu)
EVT_MENU(ID_IMPORT, HaView::OnImport)
EVT_NOTIFY(CLOSE_PANEL, 0, HaView::OnClosePanel)
END_EVENT_TABLE()

HaView::HaView() : wxView()
{
    wxLog::AddTraceMask(TM);
}

HaView::~HaView()
{
}

bool HaView::OnCreate([[maybe_unused]] wxDocument *doc, [[maybe_unused]] long flags)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    auto *frame = static_cast<HaMainFrame *>(wxGetApp().GetTopWindow());
    SetFrame(frame);
    m_book = frame->GetBook();
    m_book->Bind(wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGING, &HaView::OnPageChanging, this);
    m_book->Bind(wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED, &HaView::OnPageChanged, this);
    m_book->Show();
    frame->Layout();
    m_book->AddPage(new DataPanel(m_book), _("Data"));
    m_book->AddPage(new YearsPanel(m_book), _("Years"));
    m_book->AddPage(new AccountsPanel(m_book), _("Accounts"));
    m_book->AddPage(new CategoryPanel(m_book), _("Category"));
    m_book->AddPage(new RawPanel(m_book), _("Raw"));
    m_importPanel = nullptr;
    Activate(true);
    return true;
}

bool HaView::OnClose(bool deleteWindow)
{
    Activate(false);
    auto *frame = static_cast<HaMainFrame *>(GetFrame());
    frame->SetTitle(APP_NAME);
    m_book->DeleteAllPages();
    m_book->Show(false);
    return wxView::OnClose(deleteWindow);
}

void HaView::OnUpdate([[maybe_unused]] wxView *sender, [[maybe_unused]] wxObject *hint)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    GetCurrentHaPanel()->ShowDocument(GetHaDocument());
}

void HaView::OnDraw([[maybe_unused]] wxDC *dc)
{
    // do nothing.
}

void HaView::OnClosingDocument()
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
}

void HaView::OnUpdateMenu(wxUpdateUIEvent &event)
{
    Utils::DelegateEvent(GetCurrentHaPanel(), event);
}

void HaView::OnMenu(wxCommandEvent &event)
{
    Utils::DelegateEvent(GetCurrentHaPanel(), event);
}

void HaView::OnImport([[maybe_unused]] wxCommandEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    int index = wxNOT_FOUND;
    if (m_importPanel != nullptr) {
        index = m_book->FindPage(m_importPanel);
        if (index == wxNOT_FOUND) {
            m_importPanel = nullptr;
        }
    }
    if (index == wxNOT_FOUND) {
        m_importPanel = new ImportPanel(m_book);
        m_book->AddPage(m_importPanel, _("Import"));
        index = m_book->GetPageCount() - 1;
    }
    m_book->SetSelection(index);
}

void HaView::OnPageChanging(wxBookCtrlEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    int sel = event.GetOldSelection();
    auto *panel = GetHaPanel(sel);
    if (panel != nullptr) {
        panel->HideDocument();
    }
}

void HaView::OnPageChanged(wxBookCtrlEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    int sel = event.GetSelection();
    auto *panel = GetHaPanel(sel);
    if (panel != nullptr) {
        panel->ShowDocument(GetHaDocument());
    }
}

void HaView::SaveContents()
{
    GetCurrentHaPanel()->TrySaveContents();
}

void HaView::OnClosePanel(wxNotifyEvent &event)
{
    HaPanel *panel = static_cast<HaPanel *>(event.GetClientData());
    if (panel != nullptr) {
        m_book->SetSelection(0);
        m_book->DeletePage(m_book->FindPage(panel));
    }
}

void HaView::ClosePanel(HaPanel *panel)
{
    wxNotifyEvent event(CLOSE_PANEL);
    event.SetClientData(panel);
    QueueEvent(event.Clone());
}

HaDocument *HaView::GetHaDocument() const
{
    return dynamic_cast<HaDocument *>(GetDocument());
}

HaPanel *HaView::GetHaPanel(int sel) const
{
    return dynamic_cast<HaPanel *>(m_book->GetPage(sel));
}

HaPanel *HaView::GetCurrentHaPanel() const
{
    return dynamic_cast<HaPanel *>(m_book->GetCurrentPage());
}
