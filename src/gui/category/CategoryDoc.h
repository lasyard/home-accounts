#ifndef _HA_CATEGORY_CATEGORY_DOC_H_
#define _HA_CATEGORY_CATEGORY_DOC_H_

#include "../HaCsv.h"

#include "csv/str.h"

class CategoryDoc : public HaCsv
{
public:
    static constexpr int ID_COL = 0;
    static constexpr int NAME_COL = 1;
    static constexpr int PARENT_COL = 2;
    static constexpr int COLS = 3;

    DECLARE_TM(CategoryDoc)

    CategoryDoc();
    virtual ~CategoryDoc();

    int64_t GetRecordId(const record_t *record) const
    {
        return *(int64_t *)get_const_field(&m_parser, record, ID_COL);
    }

    void SetRecordId(record_t *record, int64_t id) const
    {
        *(int64_t *)get_field(&m_parser, record, ID_COL) = id;
    }

    const struct str *GetRecordName(const record_t *record) const
    {
        return (const struct str *)get_const_field(&m_parser, record, NAME_COL);
    }

    void SetRecordName(record_t *record, const struct str *name) const
    {
        *(const struct str **)get_field(&m_parser, record, NAME_COL) = name;
    }

    int64_t GetRecordParent(const record_t *record) const
    {
        return *(int64_t *)get_const_field(&m_parser, record, PARENT_COL);
    }

    void SetRecordParent(record_t *record, int64_t parent) const
    {
        *(int64_t *)get_field(&m_parser, record, PARENT_COL) = parent;
    }

protected:
    bool AfterRead() override;

    void SetNewRecord(int index) override;
    bool IsRecordEmpty(record_t *record) override;

private:
    static constexpr const column_type COL_TYPES[COLS] = {
        CT_INT,
        CT_STR,
        CT_INT,
    };

    static constexpr const str COL_TITLES[COLS] = {
        {    wxTRANSLATE("Id"), 2, false},
        {  wxTRANSLATE("Name"), 4, false},
        {wxTRANSLATE("Parent"), 6, false},
    };

    mutable int m_maxId;
};

#endif /* _HA_CATEGORY_CATEGORY_DOC_H_ */
