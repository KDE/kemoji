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

extern KEMOJI_EXPORT const QString None;
extern KEMOJI_EXPORT const QString All;
extern KEMOJI_EXPORT const QString Recent;
extern KEMOJI_EXPORT const QString Favorite;
extern KEMOJI_EXPORT const QString Smileys;
extern KEMOJI_EXPORT const QString People;
extern KEMOJI_EXPORT const QString Animals;
extern KEMOJI_EXPORT const QString Food;
extern KEMOJI_EXPORT const QString Travel;
extern KEMOJI_EXPORT const QString Activities;
extern KEMOJI_EXPORT const QString Objects;
extern KEMOJI_EXPORT const QString Symbols;
extern KEMOJI_EXPORT const QString Flags;

enum CategoryType {
    Emoji,
    Unicode,
    Custom,
};
Q_ENUM_NS(CategoryType);

using Id = QString;
}
