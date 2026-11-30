/*
 *  SPDX-FileCopyrightText: 2026 James Graham <james.h.graham@protonmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "categoryattached.h"
#include "dict.h"

using namespace KEmoji;
using namespace KEmoji::Categories;

CategoryAttached::CategoryAttached(QObject *parent)
    : QObject(parent)
{
}

Categories::Id CategoryAttached::category() const
{
    return m_category;
}

void CategoryAttached::setCategory(Categories::Id category)
{
    if (m_category == category) {
        return;
    }
    m_category = category;
    Q_EMIT categoryChanged();
}

QString CategoryAttached::name() const
{
    return Dict::instance().nameForCategory(m_category);
}

QString CategoryAttached::iconName() const
{
    return Dict::instance().iconNameForCategory(m_category);
}

CategoryAttached *CategoryAttached::qmlAttachedProperties(QObject *object)
{
    return new CategoryAttached(object);
}

#include "moc_categoryattached.cpp"
