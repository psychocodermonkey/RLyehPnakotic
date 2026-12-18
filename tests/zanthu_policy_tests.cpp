// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#include "RLyehPnakotic/Pnakotic.h"
#include "test_framework.h"

#include <array>
#include <cstdint>
#include <string_view>

namespace {

using namespace RLyeh::Pnakotic;

struct Fixture
{
  std::string_view date;
  std::string_view hash;
  std::string_view version;
  std::int32_t dateDelta;
  std::int32_t packageVersion; // Minutes from epoch midnight to 06:00 UTC on the commit date.
};

// Synthetic Zanthu dates and hexadecimal identifiers may be supplemented
// with real commit history as it grows. No Git lookup occurs in the test.
// Public strings were calculated separately using the six fixed round constants.
constexpr std::array FIXTURES = {
  Fixture{"2026-12-13", "abcdef0", "-339.102.-228.316", -1, -1080},
  Fixture{"2026-12-13", "1234567", "71.-80.-298.268", -1, -1080},
  Fixture{"2026-12-14", "abcdef0", "-39.-292.337.-491", 0, 360},
  Fixture{"2026-12-14", "1234567", "317.-130.132.-3", 0, 360},
  Fixture{"2026-12-15", "abcdef0", "-75.-433.-470.-334", 1, 1800},
  Fixture{"2026-12-15", "1234567", "-211.-58.-377.-320", 1, 1800},
  Fixture{"2027-12-31", "abcdef0", "397.281.-87.-280", 382, 550440},
  Fixture{"2027-12-31", "1234567", "343.-92.-19.290", 382, 550440},
  Fixture{"2028-01-01", "abcdef0", "-27.450.-320.-125", 383, 551880},
  Fixture{"2028-01-01", "1234567", "-369.-21.297.-117", 383, 551880},
  Fixture{"2028-02-28", "abcdef0", "386.122.90.117", 441, 635400},
  Fixture{"2028-02-28", "1234567", "198.401.-398.163", 441, 635400},
  Fixture{"2028-02-29", "abcdef0", "306.373.216.334", 442, 636840},
  Fixture{"2028-02-29", "1234567", "465.-476.-207.53", 442, 636840},
  Fixture{"2028-03-01", "abcdef0", "-29.66.-316.445", 443, 638280},
  Fixture{"2028-03-01", "1234567", "227.81.490.116", 443, 638280},
};

static_assert(FIXTURES.size() == 16);
static_assert(Projects::RLyehZanthu.epoch == "2026-12-14");
constexpr SCMVersionResult COMPILE_TIME_KNOWN_VERSION =
  EncodeSCMVersion(Projects::RLyehZanthu, "2026-12-14", "abcdef0");
static_assert(COMPILE_TIME_KNOWN_VERSION.valid());
static_assert(COMPILE_TIME_KNOWN_VERSION.version.view() == "-39.-292.337.-491");
static_assert(COMPILE_TIME_KNOWN_VERSION.dateDelta == 0);
static_assert(COMPILE_TIME_KNOWN_VERSION.commitPrefix == 0xABCDEFu);

TEST(RLyehZanthuPolicy, DefinesProjectPolicy)
{
  EXPECT_EQ(Projects::RLyehZanthu.id, ProjectId::RLyehZanthu);
  EXPECT_EQ(Projects::RLyehZanthu.displayName, "R'Lyeh Zanthu");
  EXPECT_EQ(Projects::RLyehZanthu.epoch, "2026-12-14");
  EXPECT_FALSE(Projects::RLyehZanthu.provisionalEpoch);
}

TEST(RLyehZanthuPolicy, AppearsInSupportedProjects)
{
  bool found = false;
  for (const ProjectPolicy& project : Projects::Supported)
    found |= project.id == ProjectId::RLyehZanthu;
  EXPECT_TRUE(found);
}

TEST(RLyehZanthuPolicy, EncodesAndDecodesCommitSamples)
{
  for (const Fixture& fixture : FIXTURES)
  {
    const int failuresBefore = TestFramework::failures;
    const SCMVersionResult encoded = EncodeSCMVersion(Projects::RLyehZanthu, fixture.date, fixture.hash);
    EXPECT_TRUE(encoded.valid()) << fixture.hash;
    if (encoded.valid())
    {
      EXPECT_EQ(encoded.version.view(), fixture.version) << fixture.hash;
      EXPECT_EQ(encoded.dateDelta, fixture.dateDelta) << fixture.hash;
      EXPECT_EQ(encoded.packageVersion(), fixture.packageVersion) << fixture.hash;

      const SCMLocatorResult decoded = DecodeSCMVersion(Projects::RLyehZanthu, encoded.version.view());
      EXPECT_TRUE(decoded.valid()) << fixture.hash;
      if (decoded.valid())
      {
        EXPECT_EQ(decoded.commitDate.view(), fixture.date) << fixture.hash;
        EXPECT_EQ(decoded.commitPrefix.view(), fixture.hash.substr(0, 6)) << fixture.hash;
        EXPECT_EQ(decoded.dateDelta, fixture.dateDelta) << fixture.hash;
        EXPECT_EQ(decoded.packageVersion(), fixture.packageVersion) << fixture.hash;
        EXPECT_EQ(decoded.packageVersion(), encoded.packageVersion()) << fixture.hash;
      }
    }

    TestFramework::ReportCommitSample(fixture.date, fixture.hash, TestFramework::failures == failuresBefore);
  }
}

// Pre-epoch versions remain negative after decoding. Same-day hashes
// intentionally share a package version while public versions differ.
TEST(RLyehZanthuPolicy, PreservesPackageVersionsAcrossCalendarTransitions)
{
  constexpr auto project = Projects::RLyehZanthu;
  constexpr auto& dates = FIXTURES;
  constexpr SCMVersionResult encoded = EncodeSCMVersion(project, dates.front().date, dates.front().hash);
  constexpr SCMLocatorResult decoded = DecodeSCMVersion(project, encoded.version.view());
  static_assert(encoded.valid() && encoded.packageVersion() == -1080);
  static_assert(decoded.valid() && decoded.packageVersion() == -1080);

  SCMVersionResult previous = encoded;
  for (std::size_t i = 1; i < dates.size(); ++i)
  {
    const Fixture& fixture = dates[i];
    const SCMVersionResult current = EncodeSCMVersion(project, fixture.date, fixture.hash);
    ASSERT_TRUE(current.valid());
    if (fixture.date == dates[i - 1].date)
    {
      EXPECT_EQ(current.packageVersion(), previous.packageVersion()) << fixture.date;
      EXPECT_TRUE(current.version.view() != previous.version.view()) << fixture.date;
    }
    else
      EXPECT_TRUE(current.packageVersion() > previous.packageVersion()) << fixture.date;
    previous = current;
  }
}

} // namespace
