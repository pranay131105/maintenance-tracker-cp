#include <gtest/gtest.h>
#include <cstdio>
#include <string>
extern "C" {
#include "report.h"
}

class ReportTest : public ::testing::Test {
protected:
    EquipmentList list;
    Date today = {2026, 12, 20};

    void add(int id, int interval, Date last)
    {
        Equipment e = {};
        e.id = id;
        snprintf(e.name, sizeof e.name, "Machine %d", id);
        e.intervalDays = interval;
        e.lastService = last;
        ASSERT_EQ(STATUS_OK, addEquipment(&list, &e));
    }
    void SetUp() override
    {
        initList(&list);
        add(1001, 30, {2026, 10, 1});   /* overdue */
        add(1002, 30, {2026, 12, 1});   /* due 12-31, 11 days away -> ok */
        add(1003, 20, {2026, 12, 5});   /* due 12-25 -> due soon */
        add(1004, 90, {2026, 12, 10});  /* ok */
    }
};

TEST_F(ReportTest, CountsOverdue) { EXPECT_EQ(1, countByStatus(&list, today, MAINT_OVERDUE)); }
TEST_F(ReportTest, CountsDueSoon) { EXPECT_EQ(1, countByStatus(&list, today, MAINT_DUE_SOON)); }
TEST_F(ReportTest, CountsOk) { EXPECT_EQ(2, countByStatus(&list, today, MAINT_OK)); }
TEST_F(ReportTest, CountOnNullListIsZero)
{
    EXPECT_EQ(0, countByStatus(nullptr, today, MAINT_OK));
}
TEST_F(ReportTest, OverdueReportRejectsNullOutput)
{
    EXPECT_EQ(ERR_NULL, printOverdueReport(nullptr, &list, today));
}
TEST_F(ReportTest, OverdueReportListsOverdueItem)
{
    FILE *tmp = tmpfile();
    ASSERT_NE(nullptr, tmp);
    EXPECT_EQ(STATUS_OK, printOverdueReport(tmp, &list, today));
    rewind(tmp);
    char buffer[512] = {0};
    size_t n = fread(buffer, 1, sizeof buffer - 1, tmp);
    buffer[n] = '\0';
    fclose(tmp);
    EXPECT_NE(std::string::npos, std::string(buffer).find("1001"));
    EXPECT_EQ(std::string::npos, std::string(buffer).find("1004"));
}
TEST(ReportEmpty, OverdueReportSaysNoneWhenEmpty)
{
    EquipmentList empty;
    initList(&empty);
    FILE *tmp = tmpfile();
    ASSERT_NE(nullptr, tmp);
    printOverdueReport(tmp, &empty, {2026, 12, 20});
    rewind(tmp);
    char buffer[256] = {0};
    size_t n = fread(buffer, 1, sizeof buffer - 1, tmp);
    buffer[n] = '\0';
    fclose(tmp);
    EXPECT_NE(std::string::npos, std::string(buffer).find("No equipment is overdue"));
}
