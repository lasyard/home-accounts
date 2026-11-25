#include <wx/log.h>
#include <wx/translation.h>

#include "CategoryDoc.h"

CategoryDoc::CategoryDoc() : HaCsv(), m_maxId(-1)
{
    wxLog::AddTraceMask(TM);
    SetParser(COLS, COL_TYPES, COL_TITLES);
}

CategoryDoc::~CategoryDoc()
{
    if (!m_records_owned) {
        for (auto &[id, record] : m_map) {
            free_record(&m_parser, record);
        }
    }
}

record_t *CategoryDoc::InsertRecord(const wxString &name, int64_t parent)
{
    wxASSERT(!m_records_owned);
    record_t *record = new_record(&m_parser);
    return_null_if_null(record);
    SetRecordId(record, ++m_maxId);
    SetRecordValueString(record, NAME_COL, name);
    SetRecordParent(record, parent);
    m_map[GetRecordId(record)] = record;
    return record;
}

void CategoryDoc::DeleteRecord(int64_t id)
{
    wxASSERT(!m_records_owned);
    auto it = m_map.find(id);
    if (it != m_map.end()) {
        free_record(&m_parser, it->second);
        m_map.erase(it);
    }
}

void CategoryDoc::CreateIndex()
{
    wxASSERT(m_records_owned);
    m_map.clear();
    m_maxId = -1;
    for (struct list_item *pos = m_records.first; pos != NULL; pos = pos->next) {
        record_t *record = get_record(pos);
        if (record->flag == RECORD_FLAG_NORMAL) {
            int64_t id = GetRecordId(record);
            if (id > m_maxId) {
                m_maxId = id;
            }
            m_map[id] = record;
        }
    }
    m_records_owned = false;
}

bool CategoryDoc::AfterRead()
{
    CreateIndex();
    return HaCsv::AfterRead();
}

bool CategoryDoc::BeforeWrite()
{
    wxASSERT(!m_records_owned);
    list_head_init(&m_records);
    for (auto &[id, record] : m_map) {
        record->list.next = NULL; // make it initialized
        list_add(&m_records, &record->list);
    }
    m_records_owned = true;
    return HaCsv::BeforeWrite();
}

bool CategoryDoc::IsRecordEmpty(record_t *record) const
{
    return record->flag == RECORD_FLAG_NORMAL && str_is_empty(GetRecordName(record));
}
