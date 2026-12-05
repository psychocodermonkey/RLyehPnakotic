// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#include "RLyehPnakotic/Pnakotic.h"
#include "test_framework.h"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace {

using namespace RLyeh::Pnakotic;

struct Fixture {
  std::string_view date;
  std::string_view hash;
  std::string_view version;
  std::int32_t dateDelta;
};

// Supplied dates and hexadecimal prefixes; no Git lookup occurs in the test.
constexpr std::array FIXTURES = {
  Fixture{"2016-02-11", "BFC530", "-408.-395.-42.-103", -992},
  Fixture{"2017-10-19", "4E59D5", "242.237.-145.-186", -376},
  Fixture{"2018-10-28", "001F4A", "345.-148.-201.321", -2},
  Fixture{"2018-10-29", "115BB1", "136.355.235.-440", -1},
  Fixture{"2018-10-30", "E3ED3E", "511.-497.55.-233", 0},
  Fixture{"2018-10-30", "648CAC", "417.39.84.-26", 0},
  Fixture{"2018-10-30", "F3FE44", "37.-26.418.259", 0},
  Fixture{"2018-10-30", "0325A7", "-91.-3.-367.-261", 0},
  Fixture{"2019-04-10", "AA3F47", "467.57.223.-486", 162},
  Fixture{"2019-07-02", "6CFAD8", "111.330.-182.-471", 245},
  Fixture{"2019-08-30", "6C6F63", "-282.-86.45.-214", 304},
  Fixture{"2020-04-27", "3170FA", "-495.-485.-81.13", 545},
  Fixture{"2020-11-18", "DC576C", "146.-445.91.378", 750},
  Fixture{"2020-12-14", "9541F2", "160.132.337.77", 776},
  Fixture{"2021-12-04", "BB4340", "462.-362.-430.-93", 1131},
  Fixture{"2022-01-26", "F9A5FF", "449.-236.-105.-299", 1184},
  Fixture{"2022-09-26", "0482FA", "-310.-348.-293.-113", 1427},
  Fixture{"2023-04-20", "D46932", "-274.-258.-397.92", 1633},
  Fixture{"2024-04-08", "A57F6F", "416.-17.-113.11", 1987},
  Fixture{"2024-06-05", "81EB96", "-62.373.234.230", 2045},
  Fixture{"2024-11-26", "A9B832", "-394.-278.-378.439", 2219},
  Fixture{"2025-07-01", "E1F074", "300.-389.328.-181", 2436},
  Fixture{"2026-08-12", "DD941D", "-278.346.-423.299", 2843},
};

static_assert(FIXTURES.size() == 23);
static_assert(Projects::NonRLyeh.epoch == "2018-10-30");
constexpr SCMVersionResult COMPILE_TIME_KNOWN_VERSION = EncodeSCMVersion(Projects::NonRLyeh, "2019-04-10", "AA3F47");
static_assert(COMPILE_TIME_KNOWN_VERSION.valid());
static_assert(COMPILE_TIME_KNOWN_VERSION.version.view() == "467.57.223.-486");
static_assert(COMPILE_TIME_KNOWN_VERSION.dateDelta == 162);
static_assert(COMPILE_TIME_KNOWN_VERSION.commitPrefix == 0xAA3F47u);

TEST(NonRLyehPolicy, DefinesProjectPolicy) {
  EXPECT_EQ(Projects::NonRLyeh.id, ProjectId::NonRLyeh);
  EXPECT_EQ(Projects::NonRLyeh.displayName, "Non-R'Lyeh Application");
  EXPECT_EQ(Projects::NonRLyeh.epoch, "2018-10-30");
  EXPECT_TRUE(Projects::NonRLyeh.provisionalEpoch);
}

TEST(NonRLyehPolicy, AppearsInSupportedProjects) {
  bool found = false;
  for (const ProjectPolicy& project : Projects::Supported)
    found |= project.id == ProjectId::NonRLyeh;
  EXPECT_TRUE(found);
}

TEST(NonRLyehPolicy, EncodesAndDecodesCommitSamples) {
  for (const Fixture& fixture : FIXTURES) {
    const int failuresBefore = TestFramework::failures;
    const SCMVersionResult encoded = EncodeSCMVersion(Projects::NonRLyeh, fixture.date, fixture.hash);
    EXPECT_TRUE(encoded.valid()) << fixture.hash;
    if (encoded.valid()) {
      EXPECT_EQ(encoded.version.view(), fixture.version) << fixture.hash;
      EXPECT_EQ(encoded.dateDelta, fixture.dateDelta) << fixture.hash;

      const SCMLocatorResult decoded = DecodeSCMVersion(Projects::NonRLyeh, encoded.version.view());
      EXPECT_TRUE(decoded.valid()) << fixture.hash;
      if (decoded.valid()) {
        std::string expectedPrefix(fixture.hash.substr(0, 6));
        for (char& digit : expectedPrefix)
          if (digit >= 'A' && digit <= 'F')
            digit = static_cast<char>(digit + ('a' - 'A'));

        EXPECT_EQ(decoded.commitDate.view(), fixture.date) << fixture.hash;
        EXPECT_EQ(decoded.commitPrefix.view(), expectedPrefix) << fixture.hash;
        EXPECT_EQ(decoded.dateDelta, fixture.dateDelta) << fixture.hash;
      }
    }

    TestFramework::ReportCommitSample(fixture.date, fixture.hash, TestFramework::failures == failuresBefore);
  }
}

} // namespace
