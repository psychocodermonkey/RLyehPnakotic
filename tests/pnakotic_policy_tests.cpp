// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#include "RLyehPnakotic/Pnakotic.h"
#include "PnakoticBuildVersion.h"
#include "test_framework.h"

#include <array>
#include <chrono>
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
  Fixture{"2026-08-16", "015aa43", "-95.-79.418.415", -1, -1080},
  Fixture{"2026-08-16", "1219f3b", "56.-192.466.424", -1, -1080},
  Fixture{"2026-08-16", "52e95ba", "-376.-141.6.158", -1, -1080},
  Fixture{"2026-08-16", "6c8affa", "-65.272.-167.330", -1, -1080},
  Fixture{"2026-08-16", "a0ab8d1", "-85.-101.162.294", -1, -1080},
  Fixture{"2026-08-16", "e772bda", "496.196.196.106", -1, -1080},
  Fixture{"2026-08-17", "0b0f747", "-309.341.-213.384", 0, 360},
  Fixture{"2026-08-17", "546bdbb", "-267.-19.-217.169", 0, 360},
  Fixture{"2026-08-17", "5b05afb", "178.165.-225.-457", 0, 360},
  Fixture{"2026-08-17", "6a75cdd", "3.287.95.-7", 0, 360},
  Fixture{"2026-08-17", "82dc583", "318.117.163.440", 0, 360},
  Fixture{"2026-08-17", "ffe87e2", "48.221.381.293", 0, 360},
  Fixture{"2026-08-18", "100501c", "-140.-110.-271.-119", 1, 1800},
  Fixture{"2026-08-18", "187a7e3", "-231.-74.-393.39", 1, 1800},
  Fixture{"2026-08-18", "1dc0945", "-309.383.-59.469", 1, 1800},
  Fixture{"2026-08-18", "575834a", "211.6.-90.-67", 1, 1800},
  Fixture{"2026-08-18", "a5a8876", "-461.-404.-407.430", 1, 1800},
  Fixture{"2026-08-18", "b2da447", "193.-158.455.486", 1, 1800},
  Fixture{"2026-11-21", "b9bcc9f", "-48.18.63.-69", 96, 138600},
  Fixture{"2026-11-22", "7232490", "364.-328.300.-83", 97, 140040},
};

// Synthetic dates straddle the project epoch, year end and leap day.
constexpr std::array CALENDAR_FIXTURES = {
  Fixture{"2026-08-16", "abcdef0", "-339.102.-228.316", -1, -1080},
  Fixture{"2026-08-17", "abcdef0", "-39.-292.337.-491", 0, 360},
  Fixture{"2026-08-18", "abcdef0", "-75.-433.-470.-334", 1, 1800},
  Fixture{"2027-12-31", "abcdef0", "465.-141.-135.-195", 501, 721800},
  Fixture{"2028-01-01", "abcdef0", "-479.224.-219.-276", 502, 723240},
  Fixture{"2028-02-28", "abcdef0", "-176.431.-247.123", 560, 806760},
  Fixture{"2028-02-29", "abcdef0", "164.-1.39.69", 561, 808200},
  Fixture{"2028-03-01", "abcdef0", "-268.471.-109.200", 562, 809640},
};

static_assert(FIXTURES.size() == 20);
static_assert(Projects::RLyehPnakotic.epoch == "2026-08-17");
constexpr SCMVersionResult COMPILE_TIME_KNOWN_VERSION =
  EncodeSCMVersion(Projects::RLyehPnakotic, "2026-08-17", "546bdbb");
static_assert(COMPILE_TIME_KNOWN_VERSION.valid());
static_assert(COMPILE_TIME_KNOWN_VERSION.version.view() == "-267.-19.-217.169");
static_assert(COMPILE_TIME_KNOWN_VERSION.dateDelta == 0);
static_assert(COMPILE_TIME_KNOWN_VERSION.commitPrefix == 0x546BDBu);

constexpr auto UTC_MIDNIGHT = std::chrono::sys_days{std::chrono::year{2026} / 8 / 17};
static_assert(FormatCalendarDate(std::chrono::floor<std::chrono::days>(UTC_MIDNIGHT - std::chrono::seconds{1})).view() ==
              "2026-08-16");
static_assert(FormatCalendarDate(std::chrono::floor<std::chrono::days>(UTC_MIDNIGHT)).view() == "2026-08-17");

TEST(RLyehPnakoticPolicy, EncodesCurrentCommitFromUTCMetadata)
{
  EXPECT_TRUE(Build::Version.valid());
  const SCMLocatorResult decoded = DecodeSCMVersion(Projects::RLyehPnakotic, Build::Version.version.view());
  ASSERT_TRUE(decoded.valid());
  EXPECT_EQ(decoded.commitDate.view(), Build::CommitDate.view());
  EXPECT_EQ(decoded.commitPrefix.view(), std::string_view(Build::CommitHash, 6));
}

TEST(RLyehPnakoticPolicy, DefinesProjectPolicy)
{
  EXPECT_EQ(Projects::RLyehPnakotic.id, ProjectId::RLyehPnakotic);
  EXPECT_EQ(Projects::RLyehPnakotic.displayName, "R'Lyeh Pnakotic");
  EXPECT_EQ(Projects::RLyehPnakotic.epoch, "2026-08-17");
  EXPECT_FALSE(Projects::RLyehPnakotic.provisionalEpoch);
}

TEST(RLyehPnakoticPolicy, AppearsInSupportedProjects)
{
  bool found = false;
  for (const ProjectPolicy& project : Projects::Supported)
    found |= project.id == ProjectId::RLyehPnakotic;
  EXPECT_TRUE(found);
}

TEST(RLyehPnakoticPolicy, EncodesAndDecodesCommitSamples)
{
  for (const Fixture& fixture : FIXTURES)
  {
    const int failuresBefore = TestFramework::failures;
    const SCMVersionResult encoded = EncodeSCMVersion(Projects::RLyehPnakotic, fixture.date, fixture.hash);
    EXPECT_TRUE(encoded.valid()) << fixture.hash;
    if (encoded.valid())
    {
      EXPECT_EQ(encoded.version.view(), fixture.version) << fixture.hash;
      EXPECT_EQ(encoded.dateDelta, fixture.dateDelta) << fixture.hash;
      EXPECT_EQ(encoded.packageVersion(), fixture.packageVersion) << fixture.hash;

      const SCMLocatorResult decoded = DecodeSCMVersion(Projects::RLyehPnakotic, encoded.version.view());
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
TEST(RLyehPnakoticPolicy, PreservesPackageVersionsAcrossCalendarTransitions)
{
  constexpr auto project = Projects::RLyehPnakotic;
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
