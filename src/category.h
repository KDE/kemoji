/*
    SPDX-FileCopyrightText: 2022 Weng Xuetian <wegnxt@gmail.com>
    SPDX-FileCopyrightText: 2025 James Graham <james.h.graham@protonmail.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>

#include <KLocalizedString>

#include "kemoji_export.h"

/*!
 * \namespace KEmoji::Categories
 * \inmodule KEmoji
 */
namespace KEmoji::Categories
{
Q_NAMESPACE_EXPORT(KEMOJI_EXPORT)

constexpr QString None = QString();
constexpr QString All = QStringLiteral("all");
constexpr QString Recent = QStringLiteral("recent");
constexpr QString Favorite = QStringLiteral("favorite");
constexpr QString Smileys = QStringLiteral("smiley");
constexpr QString People = QStringLiteral("people");
constexpr QString Animals = QStringLiteral("animals");
constexpr QString Food = QStringLiteral("food");
constexpr QString Travel = QStringLiteral("travel");
constexpr QString Activities = QStringLiteral("activities");
constexpr QString Objects = QStringLiteral("objects");
constexpr QString Symbols = QStringLiteral("symbols");
constexpr QString Flags = QStringLiteral("flags");

enum CategoryType {
    Emoji,
    Unicode,
    Custom,
};
Q_ENUM_NS(CategoryType);

using Id = QString;
}
