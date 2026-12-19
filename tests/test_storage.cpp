#include <gtest/gtest.h>
#include <cstdio>
extern "C" {
#include "storage.h"
}

static const char *TEMP_FILE = "test_storage_tmp.txt";

class StorageTest : public ::testing::Test {
protected:
    void TearDown() override { std::remove(TEMP_FILE); }
    void writeRaw(const char *text)
    {
        FILE *f = std::fopen(TEMP_FILE, "w");
        ASSERT_NE(nullptr, f);
        std::fputs(text, f);
        std::fclose(f);
    }
};

TEST_F(StorageTest, SaveThenLoadRoundTrip)
{
    EquipmentList original;
    initList(&original);
    Equipment e = {};
    e.id = 1234;
    snprintf(e.name, sizeof e.name, "Drill Press");
    e.intervalDays = 45;
    e.lastService = {2026, 11, 5};
    ASSERT_EQ(STATUS_OK, addEquipment(&original, &e));

    ASSERT_EQ(STATUS_OK, saveToFile(TEMP_FILE, &original));
    EquipmentList loaded;
    ASSERT_EQ(STATUS_OK, loadFromFile(TEMP_FILE, &loaded));
    ASSERT_EQ(1, loaded.count);
    EXPECT_EQ(1234, loaded.items[0].id);
    EXPECT_STREQ("Drill Press", loaded.items[0].name);
    EXPECT_EQ(45, loaded.items[0].intervalDays);
    EXPECT_EQ(5, loaded.items[0].lastService.day);
}
TEST_F(StorageTest, LoadMissingFileReturnsFileError)
{
    EquipmentList list;
    EXPECT_EQ(ERR_FILE, loadFromFile("no_such_file_here.txt", &list));
    EXPECT_EQ(0, list.count);
}
TEST_F(StorageTest, LoadRejectsMalformedLine)
{
    writeRaw("1001|Press|abc|2026-01-01\n");
    EquipmentList list;
    EXPECT_EQ(ERR_FORMAT, loadFromFile(TEMP_FILE, &list));
    EXPECT_EQ(0, list.count);
}
TEST_F(StorageTest, LoadRejectsMissingFields)
{
    writeRaw("1001|Press|30\n");
    EquipmentList list;
    EXPECT_EQ(ERR_FORMAT, loadFromFile(TEMP_FILE, &list));
}
TEST_F(StorageTest, LoadRejectsDuplicateIds)
{
    writeRaw("1001|A|30|2026-01-01\n1001|B|30|2026-01-01\n");
    EquipmentList list;
    EXPECT_EQ(ERR_FORMAT, loadFromFile(TEMP_FILE, &list));
    EXPECT_EQ(0, list.count);
}
TEST_F(StorageTest, NullArgumentsRejected)
{
    EquipmentList list;
    initList(&list);
    EXPECT_EQ(ERR_NULL, saveToFile(nullptr, &list));
    EXPECT_EQ(ERR_NULL, loadFromFile(TEMP_FILE, nullptr));
}
