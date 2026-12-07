/*
 *  SPDX-FileCopyrightText: 2026 James Graham <james.h.graham@protonmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QJSEngine>
#include <QQmlEngine>
#include <QtQmlIntegration/qqmlintegration.h>

#include "dict.h"

/*!
 * \qmltype Dict
 * \inqmlmodule org.kde.kemoji
 * \nativetype KEmoji::Dict
 *
 * \brief Singleton providing the emoji dictionary.
 */
class DictForeign
{
    Q_GADGET
    QML_FOREIGN(KEmoji::Dict)
    QML_NAMED_ELEMENT(Dict)
    QML_SINGLETON

public:
    static KEmoji::Dict *create(QQmlEngine *, QJSEngine *)
    {
        auto dict = &KEmoji::Dict::instance();
        QJSEngine::setObjectOwnership(dict, QJSEngine::CppOwnership);
        return dict;
    }
};
