#include <gtest/gtest.h>
#include <cstdio>
extern "C" {
#include "equipment.h"
}

static Equipment makeItem(int id, int interval, Date last)
{
    Equipment e = {};
    e.id = id;
    snprintf(e.name, sizeof e.name, "Machine %d", id);
    e.intervalDays = interval;
    e.lastService = last;
    return e;
}

class EquipmentTest : public ::testing::Test {
protected:
    EquipmentList list;
    void SetUp() override { initList(&list); }
};

TEST_F(EquipmentTest, AddValidRecord)
{
    Equipment e = makeItem(1001, 30, {2026, 12, 1});
    EXPECT_EQ(STATUS_OK, addEquipment(&list, &e));
    EXPECT_EQ(1, list.count);
}
TEST_F(EquipmentTest, AddRejectsDuplicateId)
{
    Equipment e = makeItem(1001, 30, {2026, 12, 1});
    addEquipment(&list, &e);
    EXPECT_EQ(ERR_DUPLICATE, addEquipment(&list, &e));
    EXPECT_EQ(1, list.count);
}
TEST_F(EquipmentTest, AddRejectsInvalidInterval)
{
    Equipment e = makeItem(1001, 0, {2026, 12, 1});
    EXPECT_EQ(ERR_INVALID, addEquipment(&list, &e));
}
TEST_F(EquipmentTest, AddRejectsNullPointers)
{
    Equipment e = makeItem(1001, 30, {2026, 12, 1});
    EXPECT_EQ(ERR_NULL, addEquipment(nullptr, &e));
    EXPECT_EQ(ERR_NULL, addEquipment(&list, nullptr));
}
TEST_F(EquipmentTest, AddRejectsWhenFull)
{
    for (int i = 0; i < MAX_EQUIPMENT; i++) {
        Equipment e = makeItem(MIN_ID + i, 30, {2026, 12, 1});
        ASSERT_EQ(STATUS_OK, addEquipment(&list, &e));
    }
    Equipment extra = makeItem(MAX_ID, 30, {2026, 12, 1});
    EXPECT_EQ(ERR_FULL, addEquipment(&list, &extra));
}

TEST_F(EquipmentTest, FindReturnsIndexWhenPresent)
{
    Equipment a = makeItem(1001, 30, {2026, 12, 1});
    Equipment b = makeItem(1002, 30, {2026, 12, 1});
    addEquipment(&list, &a);
    addEquipment(&list, &b);
    EXPECT_EQ(1, findEquipmentById(&list, 1002));
}
TEST_F(EquipmentTest, FindReturnsMinusOneWhenMissing)
{
    EXPECT_EQ(-1, findEquipmentById(&list, 1234));
}

TEST_F(EquipmentTest, UpdateChangesDate)
{
    Equipment e = makeItem(1001, 30, {2026, 1, 1});
    addEquipment(&list, &e);
    EXPECT_EQ(STATUS_OK, updateLastService(&list, 1001, {2026, 12, 15}));
    EXPECT_EQ(15, list.items[0].lastService.day);
}
TEST_F(EquipmentTest, UpdateRejectsMissingId)
{
    EXPECT_EQ(ERR_NOT_FOUND, updateLastService(&list, 1001, {2026, 12, 15}));
}
TEST_F(EquipmentTest, UpdateRejectsInvalidDate)
{
    Equipment e = makeItem(1001, 30, {2026, 1, 1});
    addEquipment(&list, &e);
    EXPECT_EQ(ERR_INVALID, updateLastService(&list, 1001, {2026, 2, 30}));
}

TEST_F(EquipmentTest, DeleteRemovesRecordAndShifts)
{
    Equipment a = makeItem(1001, 30, {2026, 12, 1});
    Equipment b = makeItem(1002, 30, {2026, 12, 1});
    addEquipment(&list, &a);
    addEquipment(&list, &b);
    EXPECT_EQ(STATUS_OK, deleteEquipment(&list, 1001));
    EXPECT_EQ(1, list.count);
    EXPECT_EQ(1002, list.items[0].id);
}
TEST_F(EquipmentTest, DeleteRejectsMissingId)
{
    EXPECT_EQ(ERR_NOT_FOUND, deleteEquipment(&list, 1001));
}

TEST(DateToDays, EpochIsZero) { EXPECT_EQ(0, dateToDays({1970, 1, 1})); }
TEST(DateToDays, ConsecutiveDaysDifferByOne)
{
    EXPECT_EQ(1, dateToDays({2026, 3, 1}) - dateToDays({2026, 2, 28}));
}
TEST(DateToDays, LeapYearHasFeb29)
{
    EXPECT_EQ(2, dateToDays({2028, 3, 1}) - dateToDays({2028, 2, 28}));
}

TEST(CalculateStatus, OkWhenFarFromDue)
{
    Equipment e = makeItem(1001, 90, {2026, 12, 1});
    EXPECT_EQ(MAINT_OK, calculateStatus(&e, {2026, 12, 20}));
}
TEST(CalculateStatus, DueSoonAtBoundary)
{
    Equipment e = makeItem(1001, 30, {2026, 12, 1});   /* due 2026-12-31 */
    EXPECT_EQ(MAINT_DUE_SOON, calculateStatus(&e, {2026, 12, 24}));
    EXPECT_EQ(MAINT_OK, calculateStatus(&e, {2026, 12, 23}));
}
TEST(CalculateStatus, DueSoonOnDueDay)
{
    Equipment e = makeItem(1001, 30, {2026, 12, 1});
    EXPECT_EQ(MAINT_DUE_SOON, calculateStatus(&e, {2026, 12, 31}));
}
TEST(CalculateStatus, OverdueOneDayAfterDue)
{
    Equipment e = makeItem(1001, 30, {2026, 12, 1});
    EXPECT_EQ(MAINT_OVERDUE, calculateStatus(&e, {2027, 1, 1}));
}

TEST_F(EquipmentTest, SortOrdersByNextServiceDay)
{
    Equipment late = makeItem(1001, 100, {2026, 12, 1});
    Equipment soon = makeItem(1002, 10, {2026, 12, 1});
    addEquipment(&list, &late);
    addEquipment(&list, &soon);
    EXPECT_EQ(STATUS_OK, sortByNextService(&list));
    EXPECT_EQ(1002, list.items[0].id);
    EXPECT_EQ(1001, list.items[1].id);
}
TEST(SortByNextService, RejectsNull)
{
    EXPECT_EQ(ERR_NULL, sortByNextService(nullptr));
}
