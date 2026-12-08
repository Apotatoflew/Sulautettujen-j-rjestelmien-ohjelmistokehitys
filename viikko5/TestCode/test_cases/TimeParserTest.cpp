#include <gtest/gtest.h>
#include "../TimeParser.h"

// Oikeat arvot
TEST(TimeParserTest, TestCaseCorrectTime) {
    char time_test[] = "000120";
    ASSERT_EQ(time_parse(time_test), 80);   // 1 min 20 s
}
TEST(TimeParserTest, TestCaseCorrectTimeHoursIgnored) {
    char time_test[] = "120005";
    ASSERT_EQ(time_parse(time_test), 5);    // tunteja ei lasketa mukaan
}

// Boundary value: sekunnit 0..59
TEST(TimeParserTest, TestCaseSecondsMax) {
    char time_test[] = "000059";
    ASSERT_EQ(time_parse(time_test), 59);
}
TEST(TimeParserTest, TestCaseSecondsOverMax) {
    char time_test[] = "000060";
    ASSERT_EQ(time_parse(time_test), TIME_VALUE_ERROR);
}
TEST(TimeParserTest, TestCaseSecondsMin) {
    char time_test[] = "000100";
    ASSERT_EQ(time_parse(time_test), 60);   // sekunnit 0 ok kun minuutteja on
}
TEST(TimeParserTest, TestCaseSecondsWayOver) {
    char time_test[] = "001067";
    ASSERT_EQ(time_parse(time_test), TIME_VALUE_ERROR);
}

// Boundary value: minuutit 0..59
TEST(TimeParserTest, TestCaseMinutesMax) {
    char time_test[] = "005900";
    ASSERT_EQ(time_parse(time_test), 59 * 60);
}
TEST(TimeParserTest, TestCaseMinutesOverMax) {
    char time_test[] = "006000";
    ASSERT_EQ(time_parse(time_test), TIME_VALUE_ERROR);
}
TEST(TimeParserTest, TestCaseMinutesMin) {
    char time_test[] = "000001";
    ASSERT_EQ(time_parse(time_test), 1);
}

// Boundary value: tunnit 0..23
TEST(TimeParserTest, TestCaseHoursMax) {
    char time_test[] = "230001";
    ASSERT_EQ(time_parse(time_test), 1);
}
TEST(TimeParserTest, TestCaseHoursOverMax) {
    char time_test[] = "240001";
    ASSERT_EQ(time_parse(time_test), TIME_VALUE_ERROR);
}

// Negatiiviset arvot
TEST(TimeParserTest, TestCaseNegativeHours) {
    char time_test[] = "-10001";
    ASSERT_EQ(time_parse(time_test), TIME_NEGATIVE_ERROR);
}
TEST(TimeParserTest, TestCaseNegativeMinutes) {
    char time_test[] = "00-101";
    ASSERT_EQ(time_parse(time_test), TIME_NEGATIVE_ERROR);
}
TEST(TimeParserTest, TestCaseNegativeSeconds) {
    char time_test[] = "0000-1";
    ASSERT_EQ(time_parse(time_test), TIME_NEGATIVE_ERROR);
}

// Muut virheet
TEST(TimeParserTest, TestCaseNullTime) {
    ASSERT_EQ(time_parse(NULL), TIME_ARRAY_ERROR);
}
TEST(TimeParserTest, TestCaseShortTime) {
    char time_test[] = "0120";
    ASSERT_EQ(time_parse(time_test), TIME_LEN_ERROR);
}
TEST(TimeParserTest, TestCaseLongTime) {
    char time_test[] = "00012000";
    ASSERT_EQ(time_parse(time_test), TIME_LEN_ERROR);
}
TEST(TimeParserTest, TestCaseCharTime) {
    char time_test[] = "0a0120";
    ASSERT_EQ(time_parse(time_test), TIME_CHAR_ERROR);
}
TEST(TimeParserTest, TestCaseZeroTime) {
    char time_test[] = "000000";
    ASSERT_EQ(time_parse(time_test), TIME_ZERO_ERROR);
}
