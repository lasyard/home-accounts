#ifndef _HA_GUI_HA_ROW_CSV_H_
#define _HA_GUI_HA_ROW_CSV_H_

#include "HaCsv.h"

class HaRowCsv : public HaCsv
{
public:
    HaRowCsv();
    virtual ~HaRowCsv();

    size_t GetRowsCount() const
    {
        return m_index.size();
    }

    const record_t *GetRecord(int pos) const
    {
        wxASSERT(0 <= pos && (size_t)pos < m_index.size());
        return m_index[pos];
    }

    record_t *GetRecord(int pos)
    {
        wxASSERT(0 <= pos && (size_t)pos < m_index.size());
        return m_index[pos];
    }

    const wxString GetValueString(int pos, int i) const;
    void SetValueString(int pos, int i, const wxString &value);

    virtual record_t *InsertRecord(int pos);
    virtual bool DeleteRecord(int pos);

protected:
    std::vector<record_t *> m_index;

    /**
     * @brief Create the index for the rows
     *
     * After `CreateIndex()` is called, the `m_index` vector will be populated with pointers to the records in the CSV.
     * The records are no longer owned by `m_records` and should not be released by the `HaCsv` destructor.
     */
    void CreateIndex();

    bool AfterRead() override;
    bool BeforeWrite() override;
};

#endif /* _HA_GUI_HA_ROW_CSV_H_ */
