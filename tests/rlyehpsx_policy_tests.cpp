// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#include "RLyehPnakotic/Pnakotic.h"
#include "test_framework.h"

#include <array>
#include <cstdint>
#include <limits>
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

// Real commit identities and supplied calendar dates; no Git lookup occurs in the test.
constexpr std::array FIXTURES = {
  Fixture{"2026-02-18", "0787cfb", "299.-510.153.-500", -102, -146520},
  Fixture{"2026-05-31", "29d8ac1", "484.-19.220.-487", 0, 360},
  Fixture{"2026-06-24", "0b2f603", "3.464.222.-400", 24, 34920},
  Fixture{"2026-06-27", "18e74b8", "-460.-204.151.209", 27, 39240},
  Fixture{"2026-06-30", "c353618", "413.-350.-419.-190", 30, 43560},
  Fixture{"2026-07-11", "b06c661", "-324.96.-15.242", 41, 59400},
  Fixture{"2026-07-12", "08a286e", "-44.172.164.-106", 42, 60840},
  Fixture{"2026-07-14", "3b36a99", "265.70.337.145", 44, 63720},
  Fixture{"2026-08-01", "1b5225e", "-42.153.275.-438", 62, 89640},
  Fixture{"2026-08-02", "1ca1754", "1.245.20.346", 63, 91080},
  Fixture{"2026-08-06", "32eef36", "-437.-353.-282.-230", 67, 96840},
  Fixture{"2026-08-09", "10ce90b", "299.-263.273.460", 70, 101160},
  Fixture{"2026-08-10", "11065b5", "55.-91.161.404", 71, 102600},
  Fixture{"2026-08-11", "c6ccd11", "141.-422.-5.-149", 72, 104040},
  Fixture{"2026-08-12", "138cf91", "-296.321.-5.144", 73, 105480},
  Fixture{"2026-08-13", "db7d78c", "57.-493.-352.309", 74, 106920},
  Fixture{"2026-08-16", "51c0a3a", "-265.-136.477.360", 77, 111240},
  Fixture{"2026-08-31", "95a9fea", "-216.295.-34.467", 92, 132840},
  Fixture{"2026-09-01", "6b18698", "55.-443.-106.79", 93, 134280},
  Fixture{"2026-10-20", "03d2cc2", "-126.396.-169.488", 142, 204840},
  Fixture{"2026-10-31", "03a7c93", "-5.205.-195.299", 153, 220680},
  Fixture{"2026-11-02", "4663f7f", "-463.-234.463.320", 155, 223560},
  Fixture{"2026-11-06", "453216a", "-39.-111.-511.22", 159, 229320},
  Fixture{"2026-11-07", "03605c5", "-183.-495.-170.-334", 160, 230760},
  Fixture{"2026-11-13", "131eb62", "163.387.221.340", 166, 239400},
};

// Synthetic dates straddle the project epoch, year end and leap day.
constexpr std::array CALENDAR_FIXTURES = {
  Fixture{"2026-05-30", "abcdef0", "-339.102.-228.316", -1, -1080},
  Fixture{"2026-05-31", "abcdef0", "-39.-292.337.-491", 0, 360},
  Fixture{"2026-06-01", "abcdef0", "-75.-433.-470.-334", 1, 1800},
  Fixture{"2027-12-31", "abcdef0", "287.498.-75.401", 579, 834120},
  Fixture{"2028-01-01", "abcdef0", "-349.72.-451.278", 580, 835560},
  Fixture{"2028-02-28", "abcdef0", "486.-433.-354.35", 638, 919080},
  Fixture{"2028-02-29", "abcdef0", "-97.-243.-209.-125", 639, 920520},
  Fixture{"2028-03-01", "abcdef0", "-486.150.195.29", 640, 921960},
};

static_assert(FIXTURES.size() == 25);
static_assert(Projects::RLyehPSX.epoch == "2026-05-31");
constexpr SCMVersionResult COMPILE_TIME_KNOWN_VERSION =
  EncodeSCMVersion(Projects::RLyehPSX, "2026-08-11", "c6ccd1117607ffac251ae29340f778ba72cc7587");
static_assert(COMPILE_TIME_KNOWN_VERSION.valid());
static_assert(COMPILE_TIME_KNOWN_VERSION.version.view() == "141.-422.-5.-149");
static_assert(COMPILE_TIME_KNOWN_VERSION.dateDelta == 72);
static_assert(COMPILE_TIME_KNOWN_VERSION.commitPrefix == 0xC6CCD1u);

TEST(RLyehPSXPolicy, DefinesProjectPolicy)
{
  EXPECT_EQ(Projects::RLyehPSX.id, ProjectId::RLyehPSX);
  EXPECT_EQ(Projects::RLyehPSX.displayName, "R'Lyeh PSX");
  EXPECT_EQ(Projects::RLyehPSX.epoch, "2026-05-31");
  EXPECT_TRUE(Projects::RLyehPSX.provisionalEpoch);
}

TEST(RLyehPSXPolicy, AppearsInSupportedProjects)
{
  bool found = false;
  for (const ProjectPolicy& project : Projects::Supported)
    found |= project.id == ProjectId::RLyehPSX;
  EXPECT_TRUE(found);
}

TEST(RLyehPSXPolicy, EncodesAndDecodesCommitSamples)
{
  for (const Fixture& fixture : FIXTURES)
  {
    const int failuresBefore = TestFramework::failures;
    const SCMVersionResult encoded = EncodeSCMVersion(Projects::RLyehPSX, fixture.date, fixture.hash);
    EXPECT_TRUE(encoded.valid()) << fixture.hash;
    if (encoded.valid())
    {
      EXPECT_EQ(encoded.version.view(), fixture.version) << fixture.hash;
      EXPECT_EQ(encoded.dateDelta, fixture.dateDelta) << fixture.hash;
      EXPECT_EQ(encoded.packageVersion(), fixture.packageVersion) << fixture.hash;

      const SCMLocatorResult decoded = DecodeSCMVersion(Projects::RLyehPSX, encoded.version.view());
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
TEST(RLyehPSXPolicy, PreservesPackageVersionsAcrossCalendarTransitions)
{
  constexpr auto project = Projects::RLyehPSX;
  constexpr auto& dates = CALENDAR_FIXTURES;
  constexpr SCMVersionResult encoded = EncodeSCMVersion(project, dates.front().date, dates.front().hash);
  constexpr SCMLocatorResult decoded = DecodeSCMVersion(project, encoded.version.view());
  static_assert(encoded.valid() && encoded.packageVersion() == -1080);
  static_assert(decoded.valid() && decoded.packageVersion() == -1080);

  std::int32_t previous = std::numeric_limits<std::int32_t>::min();
  for (const Fixture& fixture : dates)
  {
    const SCMVersionResult first = EncodeSCMVersion(project, fixture.date, fixture.hash);
    const SCMVersionResult second = EncodeSCMVersion(project, fixture.date, "1234567");
    ASSERT_TRUE(first.valid());
    ASSERT_TRUE(second.valid());
    EXPECT_EQ(first.version.view(), fixture.version) << fixture.date;
    EXPECT_EQ(first.packageVersion(), fixture.packageVersion) << fixture.date;
    EXPECT_TRUE(first.packageVersion() > previous) << fixture.date;
    previous = first.packageVersion();
    EXPECT_EQ(second.packageVersion(), first.packageVersion()) << fixture.date;
    EXPECT_TRUE(second.version.view() != first.version.view()) << fixture.date;

    const SCMLocatorResult decoded = DecodeSCMVersion(project, first.version.view());
    ASSERT_TRUE(decoded.valid());
    EXPECT_EQ(decoded.packageVersion(), fixture.packageVersion) << fixture.date;
    EXPECT_EQ(decoded.packageVersion(), first.packageVersion()) << fixture.date;
  }
}

} // namespace
