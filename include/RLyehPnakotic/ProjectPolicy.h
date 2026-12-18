// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "RLyehPnakotic/Version.h"

#include <array>
#include <string_view>

namespace RLyeh::Pnakotic {

// Project identity is explicit because the generic codec has no calendar
// semantics. Adding a project extends policy data without changing the shared
// permutation or payload format.
enum class ProjectId {
  RLyehPSX,
  RLyehPnakotic,
  RLyehZanthu,
  NonRLyeh,
};

// A policy binds a R'Lyeh project to its single authoritative epoch. Consumers
// should use these definitions rather than duplicate epoch strings, which could
// make encoding and decoding disagree across applications and tools.
struct ProjectPolicy {
  ProjectId id;
  std::string_view displayName;
  std::string_view epoch;
  bool provisionalEpoch;
};

namespace Projects {

// Define :: R'Lyeh PSX
// The epoch remains provisional until the manually assigned R'Lyeh PSX 0.0.0
// release. Its calendar date then replaces this value permanently. That
// three-component release is a separate policy convention and is never emitted
// by the four-component Pnakotic encoder.
inline constexpr ProjectPolicy RLyehPSX = {
  ProjectId::RLyehPSX,
  "R'Lyeh PSX",
  "2026-05-31",
  true,
};

// Define :: R'Lyeh Pnakotic
// See assets/Cause?.png and assets/Effect?.png for epoc reasoning.
inline constexpr ProjectPolicy RLyehPnakotic = {
  ProjectId::RLyehPnakotic,
  "R'Lyeh Pnakotic",
  "2026-08-17",
  false,
};

// Define :: R'Lyeh Zanthu
// Where others have forsaken their sacred duty, Zanthu shall preserve the knowledge.
inline constexpr ProjectPolicy RLyehZanthu = {
  ProjectId::RLyehZanthu,
  "R'Lyeh Zanthu",
  "2026-12-14",
  false,
};

// Define :: Non-R'Lyeh Application
// Project policy for non-R'Lyeh applications. This is a separate policy convention
// added for using this versioning for applications without embedding the codec.
// This epoch date may move as time progresses and is only a default value.
// DO NOT RELY ON THIS DATE FOR ANY PURPOSE.
// Supply your own or deal with decode breakages when it changes.
inline constexpr ProjectPolicy NonRLyeh = {
  ProjectId::NonRLyeh,
  "Non-R'Lyeh Application",
  "2018-10-30",
  true,
};

// Provides a constexpr inventory for tools such as the future GUI without
// requiring them to reproduce the set of supported policies.
// clang-format off
inline constexpr std::array Supported = {
  RLyehPSX,
  RLyehPnakotic,
  RLyehZanthu,
  NonRLyeh,
};
// clang-format on

} // namespace Projects

// Preferred policy-level entry point. The consumer supplies SCM values but the
// selected project supplies the authoritative epoch. No repository access or
// Git invocation occurs here.
[[nodiscard]] constexpr SCMVersionResult EncodeSCMVersion(const ProjectPolicy& project, std::string_view commitDate,
                                                          std::string_view fullHash) {

  return EncodeSCMVersion(commitDate, fullHash, project.epoch);
}

// Reconstructs the date and leading hash prefix under the selected project's
// epoch. It returns a locator, not complete Git provenance or a resolved commit.
[[nodiscard]] constexpr SCMLocatorResult DecodeSCMVersion(const ProjectPolicy& project, std::string_view version) {

  return DecodeSCMVersion(version, project.epoch);
}

} // namespace RLyeh::Pnakotic
