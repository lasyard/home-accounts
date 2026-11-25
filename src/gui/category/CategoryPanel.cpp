#include <wx/log.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/treectrl.h>

#include "CategoryPanel.h"

#include "../HaDefs.h"

IMPLEMENT_DYNAMIC_CLASS(CategoryPanel, HaPanel)

BEGIN_EVENT_TABLE(CategoryPanel, HaPanel)
EVT_UPDATE_UI(ID_INSERT, CategoryPanel::OnUpdateInsert)
EVT_MENU(ID_INSERT, CategoryPanel::OnInsert)
EVT_UPDATE_UI(wxID_DELETE, CategoryPanel::OnUpdateDelete)
EVT_MENU(wxID_DELETE, CategoryPanel::OnDelete)
EVT_TREE_END_LABEL_EDIT(wxID_ANY, CategoryPanel::OnEndLabelEdit)
END_EVENT_TABLE()

CategoryPanel::CategoryPanel(wxWindow *parent) : HaCsvPanel<CategoryDoc>(parent), m_nodeMap()
{
    wxLog::AddTraceMask(TM);
    auto *sizer = new wxBoxSizer(wxVERTICAL);
    m_tree = new wxTreeCtrl(
        this,
        wxID_ANY,
        wxDefaultPosition,
        wxDefaultSize,
        wxTR_HIDE_ROOT | wxTR_EDIT_LABELS | wxTR_DEFAULT_STYLE
    );
    sizer->Add(m_tree, wxSizerFlags().Expand().Proportion(1));
    SetSizer(sizer);
}

CategoryPanel::~CategoryPanel()
{
}

void CategoryPanel::ClearContents()
{
    m_tree->DeleteAllItems();
    m_nodeMap.clear();
}

const std::string CategoryPanel::GetSectionName() const
{
    return CATEGORY_SECTION_NAME;
}

bool CategoryPanel::GetDefaultContent(std::string &content)
{
    content = "Id,Name,Parent\n0,Ignore,-1\n1,Outlay,-1\n2,Income,-1\n";
    return true;
}

void CategoryPanel::ShowDoc()
{
    m_tree->AddRoot(_("Categories"));
    for (auto *record : m_csv->GetRecords()) {
        AppendItemToTree(record);
    }
    m_tree->ExpandAll();
}

void CategoryPanel::OnUpdateInsert(wxUpdateUIEvent &event)
{
    event.Enable(m_tree->GetSelection().IsOk());
}

void CategoryPanel::OnInsert([[maybe_unused]] wxCommandEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    wxTreeItemId selected = m_tree->GetSelection();
    if (!selected.IsOk()) {
        return;
    }
    auto *itemData = static_cast<CategoryItemData *>(m_tree->GetItemData(selected));
    if (!itemData) {
        return;
    }
    auto *record = m_csv->InsertRecord(_("New Category"), m_csv->GetRecordId(itemData->GetRecord()));
    wxTreeItemId item = AppendItemToTree(record);
    m_doc->Modify(true);
    m_tree->SelectItem(item);
    m_tree->EditLabel(item);
}

void CategoryPanel::OnUpdateDelete(wxUpdateUIEvent &event)
{
    wxTreeItemId selected = m_tree->GetSelection();
    event.Enable(Deletable(selected));
}

void CategoryPanel::OnDelete([[maybe_unused]] wxCommandEvent &event)
{
    wxLogTrace(TM, "\"%s\" called.", __WXFUNCTION__);
    wxTreeItemId selected = m_tree->GetSelection();
    if (!Deletable(selected)) {
        return;
    }
    auto *itemData = static_cast<CategoryItemData *>(m_tree->GetItemData(selected));
    if (!itemData) {
        return;
    }
    int result = wxMessageBox(
        wxString::Format(_("Delete category \"%s\"?"), m_tree->GetItemText(selected)),
        _("Confirm"),
        wxYES_NO | wxICON_QUESTION
    );
    if (result != wxYES) {
        return;
    }
    int64_t id = m_csv->GetRecordId(itemData->GetRecord());
    m_csv->DeleteRecord(id);
    m_nodeMap.erase(id);
    m_tree->Delete(selected);
    m_doc->Modify(true);
}

const wxTreeItemId &CategoryPanel::AppendItemToTree(record_t *record)
{
    int64_t parentId = m_csv->GetRecordParent(record);
    auto parent = m_nodeMap.find(parentId);
    wxTreeItemId parentItem = parent == m_nodeMap.end() ? m_tree->GetRootItem() : parent->second;
    int64_t id = m_csv->GetRecordId(record);
    wxTreeItemId item = m_tree->AppendItem(
        parentItem,
        m_csv->GetRecordValueString(record, CategoryDoc::NAME_COL),
        -1,
        -1,
        new CategoryItemData(record)
    );
    m_nodeMap[id] = item;
    return m_nodeMap[id];
}

void CategoryPanel::OnEndLabelEdit(wxTreeEvent &event)
{
    wxTreeItemId item = event.GetItem();
    if (!item.IsOk() || event.IsEditCancelled()) {
        event.Veto();
        return;
    }
    wxString name = event.GetLabel();
    if (name.IsEmpty()) {
        event.Veto();
        return;
    }
    auto *itemData = static_cast<CategoryItemData *>(m_tree->GetItemData(item));
    if (!itemData) {
        event.Veto();
        return;
    }
    record_t *record = itemData->GetRecord();
    m_csv->SetRecordValueString(record, CategoryDoc::NAME_COL, name);
    m_doc->Modify(true);
}
