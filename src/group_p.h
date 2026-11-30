/*
 *    SPDX-FileCopyrightText: 2026 Tobias Fella <fella@posteo.de>
 *
 *    SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QObject>

namespace KEmoji
{
/*
 * Announces changes to the data shared by all copies of a Group. Each "about to"
 * signal is emitted before the data changes and is followed by its counterpart
 * once the change is done.
 */
class GroupNotifier : public QObject
{
    Q_OBJECT

Q_SIGNALS:
    void aboutToInsert(qsizetype first, qsizetype last);
    void inserted();
    void aboutToRemove(qsizetype index);
    void removed();
    void aboutToReorder();
    void reordered();
};
}
