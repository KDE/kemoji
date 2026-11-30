/*
 *  SPDX-FileCopyrightText: 2026 Tobias Fella <fella@posteo.de>
 *
 *  SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QJSEngine>
#include <QtQmlIntegration/qqmlintegration.h>

#include "dict.h"

class QQmlEngine;

/*!
 * \qmltype Dict
 * \inqmlmodule org.kde.kemoji
 * \nativetype KEmoji::Dict
 */
struct DictForeign {
    Q_GADGET
    QML_FOREIGN(KEmoji::Dict)
    QML_NAMED_ELEMENT(Dict)
    QML_SINGLETON

public:
    static KEmoji::Dict *create(QQmlEngine *, QJSEngine *)
    {
        auto dict = &KEmoji::Dict::instance();
        // The engine must not delete the C++ singleton.
        QJSEngine::setObjectOwnership(dict, QJSEngine::CppOwnership);
        return dict;
    }
};
