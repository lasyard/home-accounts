#ifndef _HA_CATEGORY_CATEGORY_DOC_H_
#define _HA_CATEGORY_CATEGORY_DOC_H_

#include <map>
#include <ranges>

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
        return *(int64_t *)GetRecordField(record, ID_COL);
    }

    void SetRecordId(record_t *record, int64_t id) const
    {
        *(int64_t *)GetRecordField(record, ID_COL) = id;
    }

    const struct str *GetRecordName(const record_t *record) const
    {
        return (const struct str *)GetRecordField(record, NAME_COL);
    }

    int64_t GetRecordParent(const record_t *record) const
    {
        return *(int64_t *)GetRecordField(record, PARENT_COL);
    }

    void SetRecordParent(record_t *record, int64_t parent) const
    {
        *(int64_t *)GetRecordField(record, PARENT_COL) = parent;
    }

    auto GetRecords() const
    {
        return m_map | std::views::values;
    }

    record_t *InsertRecord(const wxString &name, int64_t parent);
    void DeleteRecord(int64_t id);

protected:
    std::map<int64_t, record_t *> m_map;
    mutable int m_maxId;

    /**
     * @brief Create the index for the map
     *
     * After `CreateIndex()` is called, the `m_map` map will be populated with pointers to the records in the CSV.
     * The records are no longer owned by `m_records` and should not be released by the `HaCsv` destructor.
     */
    void CreateIndex();

    bool AfterRead() override;
    bool BeforeWrite() override;

    bool IsRecordEmpty(record_t *record) const override;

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
};

#endif /* _HA_CATEGORY_CATEGORY_DOC_H_ */
