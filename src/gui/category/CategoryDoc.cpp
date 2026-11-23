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
}

bool CategoryDoc::AfterRead()
{
    m_maxId = -1;
    for (struct list_item *pos = m_records.first; pos != NULL; pos = pos->next) {
        record_t *record = get_record(pos);
        if (record->flag == RECORD_FLAG_NORMAL) {
            int64_t id = GetRecordId(record);
            if (id > m_maxId) {
                m_maxId = id;
            }
        }
    }
    return HaCsv::AfterRead();
}

void CategoryDoc::SetNewRecord(int index)
{
    auto *record = GetRecord(index);
    SetRecordId(record, ++m_maxId);
    if (index > 0) {
        auto *oldRecord = GetRecord(index - 1);
        SetRecordParent(record, GetRecordParent(oldRecord));
    }
}

bool CategoryDoc::IsRecordEmpty(record_t *record)
{
    return record->flag == RECORD_FLAG_NORMAL && str_is_empty(GetRecordName(record));
}
