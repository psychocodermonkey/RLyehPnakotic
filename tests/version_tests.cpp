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

constexpr std::string_view TEST_EPOCH = "2026-05-31";

TEST(PnakoticCodec, GeneratesConstantsDeterministically)
{
  constexpr std::array<std::uint32_t, FEISTEL_ROUNDS> expected = {
    0x31F06F1Bu, 0xE69FC233u, 0x5C211913u, 0xA6D3CF6Fu, 0xBA5AB114u, 0x4BA07C73u,
  };
  EXPECT_EQ(ROUND_CONSTANTS, expected);
  EXPECT_EQ(GenerateRoundConstants(), expected);
}

TEST(PnakoticCodec, EncodesKnownPayloads)
{
  struct Vector
  {
    std::uint64_t payload;
    std::uint64_t preFeistelBlock;
    std::uint64_t encodedBlock;
    std::string_view version;
  };

  constexpr std::array vectors = {
    Vector{0x0000000000ull, 0x0000000000ull, 0x24007C302Dull, "144.7.-244.45"},
    Vector{0x0000FFFFFFull, 0x0001FFFFFEull, 0x09EBF6114Cull, "39.-321.388.332"},
    Vector{0x4000000000ull, 0x8000000001ull, 0xFC2EFE1A47ull, "-16.-273.-122.-441"},
    Vector{0x3FFFFFFFFFull, 0x7FFFFFFFFEull, 0x045E967D66ull, "17.489.415.358"},
    Vector{0x0048C6CCD1ull, 0x00918D99A2ull, 0x2365AFEF6Bull, "141.-422.-5.-149"},
  };

  for (const Vector& vector : vectors)
  {
    const EncodeResult result = EncodePayload(vector.payload);
    ASSERT_TRUE(result.valid());
    EXPECT_EQ(result.preFeistelBlock, vector.preFeistelBlock);
    EXPECT_EQ(result.encodedBlock, vector.encodedBlock);
    EXPECT_EQ(result.version.view(), vector.version);
  }
}

TEST(PnakoticCodec, RoundTripsDeterministicPayloadSample)
{
  std::uint64_t state = 0x1928C0DEC0FFEEull;
  for (std::size_t i = 0; i < 100000; i++)
  {
    state = (state * 6364136223846793005ull) + 1442695040888963407ull;
    const std::uint64_t payload = state & PAYLOAD_MASK;
    const EncodeResult encoded = EncodePayload(payload);
    ASSERT_TRUE(encoded.valid());

    const DecodeResult decoded = DecodePublicVersion(encoded.version.view());
    ASSERT_TRUE(decoded.valid());
    EXPECT_EQ(decoded.logicalPayload, payload);

    const EncodeResult reencoded = EncodePayload(decoded.logicalPayload);
    ASSERT_TRUE(reencoded.valid());
    EXPECT_EQ(reencoded.version.view(), encoded.version.view());
  }
}

TEST(PnakoticCodec, InvertsFeistelBoundaryAndRepresentativeBlocks)
{
  constexpr std::array<std::uint64_t, 7> blocks = {
    0, 1, BLOCK_MASK, std::uint64_t{1} << 39, (std::uint64_t{1} << 20) - 1, std::uint64_t{1} << 20, 0x1928ABCDEFu,
  };

  for (const std::uint64_t block : blocks)
    EXPECT_EQ(InversePermuteBlock(PermuteBlock(block)), block);
}

TEST(PnakoticCodec, HandlesParitySuccessAndFailure)
{
  const EncodeResult valid = EncodePayload(0x1928ABCDEFu);
  ASSERT_TRUE(valid.valid());
  EXPECT_EQ(DecodePermutedBlock(valid.encodedBlock).status, CodecStatus::Valid);

  const std::uint64_t invalidParityBlock = PermuteBlock(1);
  EXPECT_EQ(DecodePermutedBlock(invalidParityBlock).status, CodecStatus::InvalidParity);
  EXPECT_EQ(DecodePublicVersion(FormatPublicVersion(invalidParityBlock).view()).status, CodecStatus::InvalidParity);
}

TEST(PnakoticCodec, AcceptsEveryPublicComponentBoundary)
{
  constexpr std::array<std::int16_t, 4> components = {-512, -1, 0, 511};
  const std::uint64_t block = ComponentsToBlock(components);
  EXPECT_EQ(BlockToComponents(block), components);
  EXPECT_EQ(FormatPublicVersion(block).view(), "-512.-1.0.511");

  const ParsedPublicVersion parsed = ParsePublicVersion("-512.-1.0.511");
  ASSERT_TRUE(parsed.valid());
  EXPECT_EQ(parsed.encodedBlock, block);

  const ParsedPublicVersion positiveOne = ParsePublicVersion("1.1.1.1");
  ASSERT_TRUE(positiveOne.valid());
  EXPECT_EQ(BlockToComponents(positiveOne.encodedBlock), (std::array<std::int16_t, 4>{1, 1, 1, 1}));
}

TEST(PnakoticCodec, RejectsMalformedPublicVersions)
{
  constexpr std::array<std::string_view, 11> malformed = {
    "", "0", "0.0", "0.0.0", "0.0.0.0.0", "0..0.0", "0.0.a.0", "+1.0.0.0", "--1.0.0.0", "1.2.3.4x", "1 2.3.4.5",
  };

  for (const std::string_view version : malformed)
    EXPECT_EQ(ParsePublicVersion(version).status, CodecStatus::MalformedPublicVersion) << version;
}

TEST(PnakoticCodec, RejectsComponentsOutsideSignedTenBitRange)
{
  EXPECT_EQ(ParsePublicVersion("-513.0.0.0").status, CodecStatus::ComponentOutOfRange);
  EXPECT_EQ(ParsePublicVersion("512.0.0.0").status, CodecStatus::ComponentOutOfRange);
  EXPECT_EQ(ParsePublicVersion("999999.0.0.0").status, CodecStatus::ComponentOutOfRange);
}

TEST(PnakoticPolicy, HandlesSignedDateDeltaBoundaries)
{
  const SCMVersionResult minimum = EncodeSCMVersion("1981-07-22", "000000", TEST_EPOCH);
  ASSERT_TRUE(minimum.valid());
  EXPECT_EQ(minimum.dateDelta, MINIMUM_DATE_DELTA);

  const SCMVersionResult zero = EncodeSCMVersion("2026-05-31", "000000", TEST_EPOCH);
  ASSERT_TRUE(zero.valid());
  EXPECT_EQ(zero.dateDelta, 0);

  const SCMVersionResult maximum = EncodeSCMVersion("2071-04-08", "ffffff", TEST_EPOCH);
  ASSERT_TRUE(maximum.valid());
  EXPECT_EQ(maximum.dateDelta, MAXIMUM_DATE_DELTA);

  EXPECT_EQ(EncodeSCMVersion("1981-07-21", "000000", TEST_EPOCH).status, PolicyStatus::DateDeltaOutOfRange);
  EXPECT_EQ(EncodeSCMVersion("2071-04-09", "ffffff", TEST_EPOCH).status, PolicyStatus::DateDeltaOutOfRange);
}

TEST(PnakoticPolicy, HandlesCommitPrefixBoundaries)
{
  const SCMVersionResult minimum = EncodeSCMVersion("2026-05-31", "000000", TEST_EPOCH);
  ASSERT_TRUE(minimum.valid());
  EXPECT_EQ(minimum.commitPrefix, 0u);

  const SCMVersionResult maximum = EncodeSCMVersion("2026-05-31", "FFFFFF", TEST_EPOCH);
  ASSERT_TRUE(maximum.valid());
  EXPECT_EQ(maximum.commitPrefix, 0xFFFFFFu);
}

TEST(PnakoticPolicy, HandlesMissingAndInvalidSCMInformation)
{
  const SCMVersionResult missingDate = EncodeSCMVersion("", "abcdef", TEST_EPOCH);
  EXPECT_FALSE(missingDate.valid());
  EXPECT_EQ(missingDate.status, PolicyStatus::InvalidCommitDate);
  EXPECT_EQ(missingDate.version.view(), "0.0.0.0");

  const SCMVersionResult missingHash = EncodeSCMVersion("2026-05-31", "", TEST_EPOCH);
  EXPECT_FALSE(missingHash.valid());
  EXPECT_EQ(missingHash.status, PolicyStatus::InvalidCommitHash);
  EXPECT_EQ(missingHash.version.view(), "0.0.0.0");

  EXPECT_EQ(EncodeSCMVersion("2026-02-30", "abcdef", TEST_EPOCH).status, PolicyStatus::InvalidCommitDate);
  EXPECT_EQ(EncodeSCMVersion("2026-05-31", "xyzxyz", TEST_EPOCH).status, PolicyStatus::InvalidCommitHash);
  EXPECT_EQ(EncodeSCMVersion("2026-05-31", "abcdef", "not-a-date").status, PolicyStatus::InvalidEpoch);
}

TEST(PnakoticPolicy, ZeroPublicBlockIsNaturallyInvalidByParity)
{
  const ParsedPublicVersion parsed = ParsePublicVersion("0.0.0.0");
  ASSERT_TRUE(parsed.valid());
  EXPECT_EQ(parsed.encodedBlock, 0u);

  const DecodeResult decoded = DecodePublicVersion("0.0.0.0");
  EXPECT_EQ(decoded.preFeistelBlock, 0xF1BE38A124ull);
  EXPECT_EQ(decoded.status, CodecStatus::InvalidParity);
}

// Package versions count minutes from project epoch midnight to 06:00 UTC.
// Pre-epoch dates stay negative. Out-of-range deltas must return zero before
// multiplication, including both extremes of the signed input type.
struct PackageFixture
{
  std::int32_t delta;
  std::int32_t expected;
};

constexpr std::array PACKAGE_FIXTURES = {
  PackageFixture{std::numeric_limits<std::int32_t>::min(), 0},
  PackageFixture{-16385, 0},
  PackageFixture{-16384, -23592600},
  PackageFixture{-2, -2520},
  PackageFixture{-1, -1080},
  PackageFixture{0, 360},
  PackageFixture{1, 1800},
  PackageFixture{2, 3240},
  PackageFixture{7, 10440},
  PackageFixture{365, 525960},
  PackageFixture{16383, 23591880},
  PackageFixture{16384, 0},
  PackageFixture{std::numeric_limits<std::int32_t>::max(), 0},
};

static_assert([] {
  for (const auto& fixture : PACKAGE_FIXTURES)
  {
    if (PackageVersion(fixture.delta) != fixture.expected)
      return false;
  }
  return true;
}());

TEST(PnakoticPolicy, NormalizesPackageVersionsWithinRange)
{
  for (const auto& fixture : PACKAGE_FIXTURES)
    EXPECT_EQ(PackageVersion(fixture.delta), fixture.expected) << fixture.delta;
}

// Zero is the invalid-result sentinel even when the stored delta is zero,
// which would yield 360 for a valid commit on the epoch date.
TEST(PnakoticPolicy, InvalidResultsHaveZeroPackageVersion)
{
  constexpr SCMVersionResult encoded = EncodeSCMVersion("invalid", "abcdef", TEST_EPOCH);
  constexpr SCMLocatorResult decoded = DecodeSCMVersion("0.0.0.0", TEST_EPOCH);
  static_assert(!encoded.valid() && encoded.packageVersion() == 0);
  static_assert(!decoded.valid() && decoded.packageVersion() == 0);
  EXPECT_EQ(encoded.packageVersion(), 0);
  EXPECT_EQ(decoded.packageVersion(), 0);
}

struct PackageDate
{
  std::string_view date;
  std::int32_t expected;
};

// Preserve negative package versions before the 2026-05-31 epoch through decoding.
TEST(PnakoticPolicy, PreservesPackageVersionsAcrossCalendarTransitions)
{
  constexpr std::array dates = {
    PackageDate{"2026-05-30", -1080},
    PackageDate{"2026-05-31", 360},
    PackageDate{"2026-06-01", 1800},
    PackageDate{"2027-12-31", 834120},
    PackageDate{"2028-01-01", 835560},
    PackageDate{"2028-02-28", 919080},
    PackageDate{"2028-02-29", 920520},
    PackageDate{"2028-03-01", 921960},
  };
  constexpr SCMVersionResult encoded = EncodeSCMVersion(dates.front().date, "abcdef0", TEST_EPOCH);
  constexpr SCMLocatorResult decoded = DecodeSCMVersion(encoded.version.view(), TEST_EPOCH);
  static_assert(encoded.valid() && encoded.packageVersion() == dates.front().expected);
  static_assert(decoded.valid() && decoded.packageVersion() == dates.front().expected);

  std::int32_t previous = std::numeric_limits<std::int32_t>::min();
  for (const PackageDate& fixture : dates)
  {
    const SCMVersionResult first = EncodeSCMVersion(fixture.date, "abcdef0", TEST_EPOCH);
    const SCMVersionResult second = EncodeSCMVersion(fixture.date, "1234567", TEST_EPOCH);
    ASSERT_TRUE(first.valid());
    ASSERT_TRUE(second.valid());
    EXPECT_EQ(first.packageVersion(), fixture.expected) << fixture.date;
    EXPECT_TRUE(first.packageVersion() > previous) << fixture.date;
    previous = first.packageVersion();
    EXPECT_EQ(second.packageVersion(), first.packageVersion()) << fixture.date;
    EXPECT_TRUE(second.version.view() != first.version.view()) << fixture.date;

    const SCMLocatorResult decoded = DecodeSCMVersion(first.version.view(), TEST_EPOCH);
    ASSERT_TRUE(decoded.valid());
    EXPECT_EQ(decoded.packageVersion(), fixture.expected) << fixture.date;
    EXPECT_EQ(decoded.packageVersion(), first.packageVersion()) << fixture.date;
  }
}

} // namespace
