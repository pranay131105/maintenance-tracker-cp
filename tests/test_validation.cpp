#include <gtest/gtest.h>
#include <string>
extern "C" {
#include "validation.h"
}

TEST(ValidateId, AcceptsMinimumBoundary) { EXPECT_EQ(1, validateId(MIN_ID)); }
TEST(ValidateId, AcceptsMaximumBoundary) { EXPECT_EQ(1, validateId(MAX_ID)); }
TEST(ValidateId, RejectsBelowMinimum) { EXPECT_EQ(0, validateId(MIN_ID - 1)); }
TEST(ValidateId, RejectsAboveMaximum) { EXPECT_EQ(0, validateId(MAX_ID + 1)); }

TEST(ValidateName, AcceptsNormalName) { EXPECT_EQ(1, validateName("CNC Lathe")); }
TEST(ValidateName, RejectsNull) { EXPECT_EQ(0, validateName(nullptr)); }
TEST(ValidateName, RejectsEmpty) { EXPECT_EQ(0, validateName("")); }
TEST(ValidateName, RejectsOnlySpaces) { EXPECT_EQ(0, validateName("   ")); }
TEST(ValidateName, RejectsSeparatorCharacter) { EXPECT_EQ(0, validateName("A|B")); }
TEST(ValidateName, AcceptsMaximumLength)
{
    std::string name(NAME_LEN - 1, 'a');
    EXPECT_EQ(1, validateName(name.c_str()));
}
TEST(ValidateName, RejectsTooLong)
{
    std::string name(NAME_LEN, 'a');
    EXPECT_EQ(0, validateName(name.c_str()));
}

TEST(ValidateInterval, AcceptsBoundaries)
{
    EXPECT_EQ(1, validateInterval(MIN_INTERVAL_DAYS));
    EXPECT_EQ(1, validateInterval(MAX_INTERVAL_DAYS));
}
TEST(ValidateInterval, RejectsOutsideBoundaries)
{
    EXPECT_EQ(0, validateInterval(0));
    EXPECT_EQ(0, validateInterval(MAX_INTERVAL_DAYS + 1));
}

TEST(ValidateDate, AcceptsLeapDay) { EXPECT_EQ(1, validateDate({2028, 2, 29})); }
TEST(ValidateDate, RejectsNonLeapFeb29) { EXPECT_EQ(0, validateDate({2027, 2, 29})); }
TEST(ValidateDate, RejectsMonth13) { EXPECT_EQ(0, validateDate({2026, 13, 1})); }
TEST(ValidateDate, RejectsDay31InApril) { EXPECT_EQ(0, validateDate({2026, 4, 31})); }
TEST(ValidateDate, RejectsYearOutOfRange) { EXPECT_EQ(0, validateDate({1999, 1, 1})); }

TEST(ParseInteger, ParsesValidNumber)
{
    int value = 0;
    EXPECT_EQ(STATUS_OK, parseInteger("1500", MIN_ID, MAX_ID, &value));
    EXPECT_EQ(1500, value);
}
TEST(ParseInteger, RejectsLetters)
{
    int value = 0;
    EXPECT_EQ(ERR_INVALID, parseInteger("12ab", MIN_ID, MAX_ID, &value));
}
TEST(ParseInteger, RejectsEmptyText)
{
    int value = 0;
    EXPECT_EQ(ERR_INVALID, parseInteger("", MIN_ID, MAX_ID, &value));
}
TEST(ParseInteger, RejectsNullPointer)
{
    EXPECT_EQ(ERR_NULL, parseInteger(nullptr, MIN_ID, MAX_ID, nullptr));
}

TEST(ParseDate, ParsesValidDate)
{
    Date d = {0, 0, 0};
    EXPECT_EQ(STATUS_OK, parseDate("2026-12-20", &d));
    EXPECT_EQ(2026, d.year);
    EXPECT_EQ(12, d.month);
    EXPECT_EQ(20, d.day);
}
TEST(ParseDate, RejectsWrongFormat)
{
    Date d;
    EXPECT_EQ(ERR_INVALID, parseDate("20/12/2026", &d));
}
TEST(ParseDate, RejectsImpossibleDate)
{
    Date d;
    EXPECT_EQ(ERR_INVALID, parseDate("2027-02-29", &d));
}
