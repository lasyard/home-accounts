#include "doctest/doctest.h"

#include <sstream>

#include "category/CategoryDoc.h"

#include "csv/str.h"

TEST_CASE("create_delete_save_sequence")
{
    CategoryDoc doc;
    
    CHECK(doc.GetRecords().size() == 0);
    
    // Insert a category
    record_t *rec1 = doc.InsertRecord(wxString("Category1"), -1);
    CHECK(rec1 != nullptr);
    CHECK(doc.GetRecords().size() == 1);
    
    // Simulate save (which triggers BeforeWrite and AfterRead)
    std::ostringstream os1;
    doc.WriteStream(os1);
    
    CHECK(doc.GetRecords().size() == 1);
    
    // Insert another category
    record_t *rec2 = doc.InsertRecord(wxString("Category2"), -1);
    CHECK(rec2 != nullptr);
    CHECK(doc.GetRecords().size() == 2);
    
    // Save again
    std::ostringstream os2;
    doc.WriteStream(os2);
    
    CHECK(doc.GetRecords().size() == 2);
    
    // Now delete one category and save again (this is where the bug occurred)
    doc.DeleteRecord(doc.GetRecordId(rec2));
    CHECK(doc.GetRecords().size() == 1);
    
    // This should not crash
    std::ostringstream os3;
    doc.WriteStream(os3);
    
    CHECK(doc.GetRecords().size() == 1);
    
    // Delete the other category and save (edge case: empty after save)
    doc.DeleteRecord(doc.GetRecordId(rec1));
    CHECK(doc.GetRecords().size() == 0);
    
    std::ostringstream os4;
    doc.WriteStream(os4);
    
    CHECK(doc.GetRecords().size() == 0);
}

TEST_CASE("delete_unsaved_category_and_save")
{
    CategoryDoc doc;
    
    // Insert a category
    record_t *rec = doc.InsertRecord(wxString("TempCategory"), -1);
    CHECK(rec != nullptr);
    int64_t rec_id = doc.GetRecordId(rec);
    
    // Delete without saving (this is the scenario from the bug)
    doc.DeleteRecord(rec_id);
    
    // Save should not crash
    std::ostringstream os;
    doc.WriteStream(os);
    
    CHECK(doc.GetRecords().size() == 0);
}

TEST_CASE("multiple_create_delete_cycles")
{
    CategoryDoc doc;
    
    for (int cycle = 0; cycle < 5; ++cycle) {
        // Create categories
        record_t *rec1 = doc.InsertRecord(wxString("Cat_") + std::to_string(cycle*2), -1);
        record_t *rec2 = doc.InsertRecord(wxString("Cat_") + std::to_string(cycle*2+1), -1);
        
        // Save
        std::ostringstream os1;
        doc.WriteStream(os1);
        
        // Delete one
        doc.DeleteRecord(doc.GetRecordId(rec1));
        
        // Save again
        std::ostringstream os2;
        doc.WriteStream(os2);
        
        // Delete the other
        doc.DeleteRecord(doc.GetRecordId(rec2));
        
        // Save final
        std::ostringstream os3;
        doc.WriteStream(os3);
    }
    
    CHECK(doc.GetRecords().size() == 0);
}
