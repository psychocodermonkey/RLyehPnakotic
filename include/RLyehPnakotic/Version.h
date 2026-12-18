// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "RLyehPnakotic/Codec.h"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace RLyeh::Pnakotic {

// The 39-bit policy payload is [15-bit signed day delta][24-bit hash prefix].
// Fifteen bits provide a range around each project's epoch while preserving
// six hexadecimal characters of commit identity.
inline constexpr std::int32_t MINIMUM_DATE_DELTA = -16384;
inline constexpr std::int32_t MAXIMUM_DATE_DELTA = 16383;
inline constexpr std::uint32_t COMMIT_PREFIX_MASK = 0xFFFFFFu;
inline constexpr std::int32_t MINUTES_PER_DAY = 1440;
inline constexpr std::int32_t PACKAGE_TIME_OFFSET = 360;

// Derives a chronologically ordered package version from the project epoch.
// All releases on the same calendar date are normalized to 06:00 UTC.
// Returns zero when the date delta exceeds the supported representation.
[[nodiscard]] constexpr std::int32_t PackageVersion(std::int32_t dateDelta) {
  if (dateDelta < MINIMUM_DATE_DELTA || dateDelta > MAXIMUM_DATE_DELTA)
    return 0;

  return (dateDelta * MINUTES_PER_DAY) + PACKAGE_TIME_OFFSET;
}

// PolicyStatus reports input and representation failures without requiring
// exceptions, keeping the complete API suitable for constant evaluation.
enum class PolicyStatus {
  Valid,
  InvalidCommitDate,
  InvalidEpoch,
  InvalidCommitHash,
  DateDeltaOutOfRange,
  MalformedPublicVersion,
  ComponentOutOfRange,
  InvalidParity,
};

// Fixed-size, null-terminated result strings keep decode allocation-free and
// constexpr-capable. Each returned view borrows its containing result object.
struct DateString {
  std::array<char, 11> characters{};

  [[nodiscard]] constexpr const char* data() const { return characters.data(); }
  [[nodiscard]] constexpr std::string_view view() const { return {characters.data(), 10}; }
};

struct HashPrefixString {
  std::array<char, 7> characters{};

  [[nodiscard]] constexpr const char* data() const { return characters.data(); }
  [[nodiscard]] constexpr std::string_view view() const { return {characters.data(), 6}; }
};

// Encoding always returns explicit validity. On failure, version contains the
// display-safe 0.0.0.0 fallback, which must never be mistaken for valid merely
// by inspecting its text.
struct SCMVersionResult {
  PolicyStatus status = PolicyStatus::InvalidCommitDate;
  PublicVersionString version = PublicVersionString::Fallback();
  std::int32_t dateDelta = 0;
  std::uint32_t commitPrefix = 0;

  [[nodiscard]] constexpr bool valid() const { return status == PolicyStatus::Valid; }
  [[nodiscard]] constexpr std::int32_t packageVersion() const { return valid() ? PackageVersion(dateDelta) : 0; }
};

// A decoded locator deliberately contains only the calendar date and leading
// six hash characters. Resolving a full commit remains a consumer repository
// operation outside Pnakotic.
struct SCMLocatorResult {
  PolicyStatus status = PolicyStatus::MalformedPublicVersion;
  DateString commitDate{};
  HashPrefixString commitPrefix{};
  std::int32_t dateDelta = 0;

  [[nodiscard]] constexpr bool valid() const { return status == PolicyStatus::Valid; }
  [[nodiscard]] constexpr std::int32_t packageVersion() const { return valid() ? PackageVersion(dateDelta) : 0; }
};

struct ParsedDate {
  bool valid = false;
  std::chrono::sys_days day{};
};

[[nodiscard]] constexpr bool IsDecimalDigit(char value) {

  return value >= '0' && value <= '9';
}

// Accepts the strict YYYY-MM-DD calendar form used by project epochs and SCM
// metadata, rejecting nonexistent dates rather than normalizing them.
[[nodiscard]] constexpr ParsedDate ParseCalendarDate(std::string_view date) {
  if (date.size() != 10 || date[4] != '-' || date[7] != '-')
    return {};

  constexpr std::array<std::size_t, 8> DATE_DIGIT_POSITIONS = {0, 1, 2, 3, 5, 6, 8, 9};

  for (const std::size_t index : DATE_DIGIT_POSITIONS) {
    if (!IsDecimalDigit(date[index]))
      return {};
  }

  const int yearValue = ((date[0] - '0') * 1000) + ((date[1] - '0') * 100) + ((date[2] - '0') * 10) + (date[3] - '0');
  const unsigned monthValue = static_cast<unsigned>(((date[5] - '0') * 10) + (date[6] - '0'));
  const unsigned dayValue = static_cast<unsigned>(((date[8] - '0') * 10) + (date[9] - '0'));

  const std::chrono::year_month_day calendarDate{std::chrono::year{yearValue}, std::chrono::month{monthValue},
                                                 std::chrono::day{dayValue}};

  if (yearValue == 0 || !calendarDate.ok())
    return {};

  return {true, std::chrono::sys_days{calendarDate}};
}

[[nodiscard]] constexpr int HexDigitValue(char value) {
  if (value >= '0' && value <= '9')
    return value - '0';

  if (value >= 'a' && value <= 'f')
    return value - 'a' + 10;

  if (value >= 'A' && value <= 'F')
    return value - 'A' + 10;

  return -1;
}

struct ParsedCommitPrefix {
  bool valid = false;
  std::uint32_t value = 0;
};

// Validates the entire supplied hexadecimal identity, then extracts its first
// six characters. This is Git's conventional 24-bit abbreviated hash prefix.
[[nodiscard]] constexpr ParsedCommitPrefix ParseCommitPrefix(std::string_view fullHash) {
  if (fullHash.size() < 6)
    return {};

  for (const char character : fullHash) {
    if (HexDigitValue(character) < 0)
      return {};
  }

  std::uint32_t prefix = 0;
  for (std::size_t i = 0; i < 6; i++)
    prefix = (prefix << 4) | static_cast<std::uint32_t>(HexDigitValue(fullHash[i]));

  return {true, prefix};
}

[[nodiscard]] constexpr PolicyStatus PolicyStatusFromCodecStatus(CodecStatus status) {
  switch (status) {
    case CodecStatus::Valid:
      return PolicyStatus::Valid;

    case CodecStatus::ComponentOutOfRange:
      return PolicyStatus::ComponentOutOfRange;

    case CodecStatus::InvalidParity:
      return PolicyStatus::InvalidParity;

    case CodecStatus::PayloadOutOfRange:

    case CodecStatus::MalformedPublicVersion:

    default:
      return PolicyStatus::MalformedPublicVersion;
  }
}

// Advanced epoch-explicit entry point used to define and test policy behavior.
// Most consumers should prefer the ProjectPolicy overload in ProjectPolicy.h
// so epochs remain authoritative rather than being duplicated at call sites.
//
// The policy layout is [15-bit signed day delta][24-bit commit prefix]. Input
// failures return a specific status and the 0.0.0.0 fallback representation.
[[nodiscard]] constexpr SCMVersionResult EncodeSCMVersion(std::string_view commitDate, std::string_view fullHash,
                                                          std::string_view epoch) {

  const ParsedDate parsedCommitDate = ParseCalendarDate(commitDate);
  if (!parsedCommitDate.valid)
    return {PolicyStatus::InvalidCommitDate};

  const ParsedDate parsedEpoch = ParseCalendarDate(epoch);
  if (!parsedEpoch.valid)
    return {PolicyStatus::InvalidEpoch};

  const ParsedCommitPrefix parsedPrefix = ParseCommitPrefix(fullHash);
  if (!parsedPrefix.valid)
    return {PolicyStatus::InvalidCommitHash};

  const auto deltaCount = (parsedCommitDate.day - parsedEpoch.day).count();
  if (deltaCount < MINIMUM_DATE_DELTA || deltaCount > MAXIMUM_DATE_DELTA)
    return {PolicyStatus::DateDeltaOutOfRange};

  const std::int32_t dateDelta = static_cast<std::int32_t>(deltaCount);
  const std::uint64_t encodedDate = static_cast<std::uint32_t>(dateDelta) & 0x7FFFu;
  const std::uint64_t payload = (encodedDate << 24) | parsedPrefix.value;
  const EncodeResult encoded = EncodePayload(payload);

  return {PolicyStatus::Valid, encoded.version, dateDelta, parsedPrefix.value};
}

[[nodiscard]] constexpr DateString FormatCalendarDate(std::chrono::sys_days day) {

  const std::chrono::year_month_day calendarDate{day};
  const int year = static_cast<int>(calendarDate.year());
  const unsigned month = static_cast<unsigned>(calendarDate.month());
  const unsigned dayOfMonth = static_cast<unsigned>(calendarDate.day());

  DateString output;
  output.characters[0] = static_cast<char>('0' + ((year / 1000) % 10));
  output.characters[1] = static_cast<char>('0' + ((year / 100) % 10));
  output.characters[2] = static_cast<char>('0' + ((year / 10) % 10));
  output.characters[3] = static_cast<char>('0' + (year % 10));
  output.characters[4] = '-';
  output.characters[5] = static_cast<char>('0' + (month / 10));
  output.characters[6] = static_cast<char>('0' + (month % 10));
  output.characters[7] = '-';
  output.characters[8] = static_cast<char>('0' + (dayOfMonth / 10));
  output.characters[9] = static_cast<char>('0' + (dayOfMonth % 10));

  return output;
}

[[nodiscard]] constexpr HashPrefixString FormatCommitPrefix(std::uint32_t prefix) {
  constexpr std::string_view HEX_DIGITS = "0123456789abcdef";
  HashPrefixString output;

  for (std::size_t i = 0; i < 6; i++) {
    const unsigned shift = static_cast<unsigned>((5 - i) * 4);
    output.characters[i] = HEX_DIGITS[(prefix >> shift) & 0xFu];
  }

  return output;
}

// Advanced inverse of the epoch-explicit encoder. A syntactically valid
// X.Y.Z.W value is accepted only if inverse permutation also recovers valid
// even parity; parity is a sanity check, not cryptographic authentication.
[[nodiscard]] constexpr SCMLocatorResult DecodeSCMVersion(std::string_view version, std::string_view epoch) {
  const ParsedDate parsedEpoch = ParseCalendarDate(epoch);
  if (!parsedEpoch.valid)
    return {PolicyStatus::InvalidEpoch};

  const DecodeResult decoded = DecodePublicVersion(version);
  if (!decoded.valid())
    return {PolicyStatusFromCodecStatus(decoded.status)};

  const std::uint16_t encodedDate = static_cast<std::uint16_t>((decoded.logicalPayload >> 24) & 0x7FFFu);
  const std::int32_t dateDelta = (encodedDate & 0x4000u) != 0 ? static_cast<std::int32_t>(encodedDate) - 0x8000 :
                                                                static_cast<std::int32_t>(encodedDate);
  const std::uint32_t prefix = static_cast<std::uint32_t>(decoded.logicalPayload & COMMIT_PREFIX_MASK);
  const std::chrono::sys_days commitDay = parsedEpoch.day + std::chrono::days{dateDelta};
  const std::chrono::year_month_day calendarDate{commitDay};
  const int year = static_cast<int>(calendarDate.year());

  if (!calendarDate.ok() || year < 1 || year > 9999)
    return {PolicyStatus::DateDeltaOutOfRange};

  return {PolicyStatus::Valid, FormatCalendarDate(commitDay), FormatCommitPrefix(prefix), dateDelta};
}

} // namespace RLyeh::Pnakotic
