#include "HaRowCsv.h"

HaRowCsv::HaRowCsv() : HaCsv()
{
}

HaRowCsv::~HaRowCsv()
{
    if (!m_records_owned) {
        for (auto *record : m_index) {
            free_record(&m_parser, record);
        }
    }
}

const wxString HaRowCsv::GetValueString(int pos, int i) const
{
    const record_t *record = GetRecord(pos);
    wxASSERT(record != nullptr);
    return GetRecordValueString(record, i);
}

void HaRowCsv::SetValueString(int pos, int i, const wxString &value)
{
    record_t *record = GetRecord(pos);
    wxASSERT(record != nullptr);
    SetRecordValueString(record, i, value);
}

record_t *HaRowCsv::InsertRecord(int pos)
{
    wxASSERT(!m_records_owned);
    record_t *record = new_record(&m_parser);
    return_null_if_null(record);
    if (pos > 0) {
        record_t *prev = GetRecord(pos - 1);
        if (prev != nullptr) {
            record = copy_hash_fields(&m_parser, record, prev);
            return_null_if_null(record);
        }
    }
    m_index.insert(std::next(m_index.begin(), pos), record);
    return record;
}

bool HaRowCsv::DeleteRecord(int pos)
{
    wxASSERT(!m_records_owned);
    record_t *record = GetRecord(pos);
    if (record != nullptr) {
        free_record(&m_parser, record);
        m_index.erase(std::next(m_index.begin(), pos));
        return true;
    }
    return false;
}

void HaRowCsv::CreateIndex()
{
    wxASSERT(m_records_owned);
    m_index.clear();
    for (struct list_item *pos = m_records.first; pos != NULL; pos = pos->next) {
        record_t *record = get_record(pos);
        m_index.push_back(record);
    }
    m_records_owned = false;
}

bool HaRowCsv::AfterRead()
{
    CreateIndex();
    return HaCsv::AfterRead();
}

// rebuild the m_records list from the m_index vector before writing
bool HaRowCsv::BeforeWrite()
{
    wxASSERT(!m_records_owned);
    list_head_init(&m_records);
    for (auto *record : m_index) {
        record->list.next = NULL; // make it initialized
        list_add(&m_records, &record->list);
    }
    m_records_owned = true;
    return HaCsv::BeforeWrite();
}
