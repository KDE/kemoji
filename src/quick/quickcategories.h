/*
 *  SPDX-FileCopyrightText: 2026 Tobias Fella <fella@posteo.de>
 *
 *  SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>

#include "category.h"

/*!
 * \qmltype Categories
 * \inqmlmodule org.kde.kemoji
 *
 * \brief The IDs of the built-in emoji categories.
 */
class QuickCategories : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Categories)
    QML_SINGLETON
    QML_EXTENDED_NAMESPACE(KEmoji::Categories)

    Q_PROPERTY(QString None MEMBER m_none CONSTANT)
    Q_PROPERTY(QString All MEMBER m_all CONSTANT)
    Q_PROPERTY(QString Recent MEMBER m_recent CONSTANT)
    Q_PROPERTY(QString Favorite MEMBER m_favorite CONSTANT)
    Q_PROPERTY(QString Smileys MEMBER m_smileys CONSTANT)
    Q_PROPERTY(QString People MEMBER m_people CONSTANT)
    Q_PROPERTY(QString Animals MEMBER m_animals CONSTANT)
    Q_PROPERTY(QString Food MEMBER m_food CONSTANT)
    Q_PROPERTY(QString Travel MEMBER m_travel CONSTANT)
    Q_PROPERTY(QString Activities MEMBER m_activities CONSTANT)
    Q_PROPERTY(QString Objects MEMBER m_objects CONSTANT)
    Q_PROPERTY(QString Symbols MEMBER m_symbols CONSTANT)
    Q_PROPERTY(QString Flags MEMBER m_flags CONSTANT)

public:
    using QObject::QObject;

private:
    const QString m_none = KEmoji::Categories::None;
    const QString m_all = KEmoji::Categories::All;
    const QString m_recent = KEmoji::Categories::Recent;
    const QString m_favorite = KEmoji::Categories::Favorite;
    const QString m_smileys = KEmoji::Categories::Smileys;
    const QString m_people = KEmoji::Categories::People;
    const QString m_animals = KEmoji::Categories::Animals;
    const QString m_food = KEmoji::Categories::Food;
    const QString m_travel = KEmoji::Categories::Travel;
    const QString m_activities = KEmoji::Categories::Activities;
    const QString m_objects = KEmoji::Categories::Objects;
    const QString m_symbols = KEmoji::Categories::Symbols;
    const QString m_flags = KEmoji::Categories::Flags;
};
