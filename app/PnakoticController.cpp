// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#include "PnakoticController.h"

#include "RLyehPnakotic/Pnakotic.h"

#include <QByteArray>
#include <QString>

#include <cstddef>
#include <string_view>

namespace {

[[nodiscard]] QString FromAscii(std::string_view text) {
  return QString::fromLatin1(text.data(), static_cast<qsizetype>(text.size()));
}

[[nodiscard]] std::string_view AsStringView(const QByteArray& text) {
  return {text.constData(), static_cast<std::size_t>(text.size())};
}

[[nodiscard]] QVariantMap InvalidProjectResult() {
  return {
    {QStringLiteral("valid"), false},
    {QStringLiteral("status"), QStringLiteral("Select a supported project.")},
  };
}

} // namespace

PnakoticController::PnakoticController(QObject* parent) : QObject(parent) {
}

QStringList PnakoticController::projects() const {
  QStringList names;
  names.reserve(static_cast<qsizetype>(RLyeh::Pnakotic::Projects::Supported.size()));
  for (const auto& project : RLyeh::Pnakotic::Projects::Supported)
    names.append(FromAscii(project.displayName));

  return names;
}

QVariantMap PnakoticController::decode(int projectIndex, const QString& version) const {
  const RLyeh::Pnakotic::ProjectPolicy* project = ProjectAt(projectIndex);

  if (project == nullptr)
    return InvalidProjectResult();

  const QByteArray versionUtf8 = version.trimmed().toUtf8();
  const RLyeh::Pnakotic::SCMLocatorResult decoded =
    RLyeh::Pnakotic::DecodeSCMVersion(*project, AsStringView(versionUtf8));

  QVariantMap result = {
    {QStringLiteral("valid"), decoded.valid()},
    {QStringLiteral("status"), StatusText(decoded.status)},
  };

  if (decoded.valid()) {
    result.insert(QStringLiteral("commitDate"), FromAscii(decoded.commitDate.view()));
    result.insert(QStringLiteral("commitPrefix"), FromAscii(decoded.commitPrefix.view()));
  }

  return result;
}

QVariantMap PnakoticController::encode(int projectIndex, const QString& commitDate, const QString& commitHash) const {
  const RLyeh::Pnakotic::ProjectPolicy* project = ProjectAt(projectIndex);

  if (project == nullptr)
    return InvalidProjectResult();

  const QByteArray dateUtf8 = commitDate.trimmed().toUtf8();
  const QByteArray hashUtf8 = commitHash.trimmed().toUtf8();
  const RLyeh::Pnakotic::SCMVersionResult encoded =
    RLyeh::Pnakotic::EncodeSCMVersion(*project, AsStringView(dateUtf8), AsStringView(hashUtf8));

  QVariantMap result = {
    {QStringLiteral("valid"), encoded.valid()},
    {QStringLiteral("status"), StatusText(encoded.status)},
  };

  if (encoded.valid())
    result.insert(QStringLiteral("version"), FromAscii(encoded.version.view()));

  return result;
}

const RLyeh::Pnakotic::ProjectPolicy* PnakoticController::ProjectAt(int projectIndex) {
  if (projectIndex < 0 || static_cast<std::size_t>(projectIndex) >= RLyeh::Pnakotic::Projects::Supported.size())
    return nullptr;

  return &RLyeh::Pnakotic::Projects::Supported[static_cast<std::size_t>(projectIndex)];
}

QString PnakoticController::StatusText(RLyeh::Pnakotic::PolicyStatus status) {

  using RLyeh::Pnakotic::PolicyStatus;
  switch (status) {

    case PolicyStatus::Valid:
      return QStringLiteral("Valid");

    case PolicyStatus::InvalidCommitDate:
      return QStringLiteral("Enter a valid commit date in YYYY-MM-DD form.");

    case PolicyStatus::InvalidEpoch:
      return QStringLiteral("The selected project has an invalid epoch.");

    case PolicyStatus::InvalidCommitHash:
      return QStringLiteral("Enter a hexadecimal commit hash containing at least six characters.");

    case PolicyStatus::DateDeltaOutOfRange:
      return QStringLiteral("The commit date is outside the selected project's supported range.");

    case PolicyStatus::MalformedPublicVersion:
      return QStringLiteral("Enter four period-separated version components.");

    case PolicyStatus::ComponentOutOfRange:
      return QStringLiteral("Each version component must be between -512 and 511.");

    case PolicyStatus::InvalidParity:
      return QStringLiteral("The public version failed its parity check.");
  }

  return QStringLiteral("Unknown Pnakotic status.");
}
