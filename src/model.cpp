/*
 *    SPDX-FileCopyrightText: 2025 James Graham <james.h.graham@protonmail.com>
 *
 *    SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "model.h"

#include "dict.h"
#include "emoji.h"
#include "group.h"
#include "group_p.h"
#include "tones.h"

using namespace KEmoji;

Model::Model(QObject *parent)
    : QAbstractListModel(parent)
{
    connectToGroup();
}

const Group &Model::emojis() const
{
    return m_emojis;
}

void Model::setEmojis(const Group &emojis)
{
    // Compare the data rather than the contents, we need to follow changes to the new group.
    if (emojis.sharesDataWith(m_emojis)) {
        return;
    }
    beginResetModel();
    m_emojis.notifier()->disconnect(this);
    m_emojis = emojis;
    connectToGroup();
    endResetModel();
    Q_EMIT emojisChanged();
}

void Model::connectToGroup()
{
    const auto notifier = m_emojis.notifier();
    connect(notifier, &GroupNotifier::aboutToInsert, this, [this](qsizetype first, qsizetype last) {
        beginInsertRows({}, first, last);
    });
    connect(notifier, &GroupNotifier::inserted, this, [this]() {
        endInsertRows();
    });
    connect(notifier, &GroupNotifier::aboutToRemove, this, [this](qsizetype row) {
        beginRemoveRows({}, row, row);
    });
    connect(notifier, &GroupNotifier::removed, this, [this]() {
        endRemoveRows();
    });
    connect(notifier, &GroupNotifier::aboutToReorder, this, [this]() {
        Q_EMIT layoutAboutToBeChanged({}, QAbstractItemModel::VerticalSortHint);
        m_reorderedIndexes = persistentIndexList();
        m_reorderedEmojis.clear();
        for (const auto &index : std::as_const(m_reorderedIndexes)) {
            m_reorderedEmojis.append(m_emojis.at(index.row()));
        }
    });
    connect(notifier, &GroupNotifier::reordered, this, [this]() {
        QModelIndexList newIndexes;
        for (const auto &emoji : std::as_const(m_reorderedEmojis)) {
            newIndexes.append(index(m_emojis.indexForEmoji(emoji)));
        }
        changePersistentIndexList(m_reorderedIndexes, newIndexes);
        Q_EMIT layoutChanged({}, QAbstractItemModel::VerticalSortHint);
    });
}

QVariant Model::data(const QModelIndex &index, int role) const
{
    if (!checkIndex(index,
                    QAbstractItemModel::CheckIndexOption::IndexIsValid | QAbstractItemModel::CheckIndexOption::ParentIsInvalid
                        | QAbstractItemModel::CheckIndexOption::DoNotUseParent)
        || index.column() != 0) {
        return {};
    }

    const auto &emoji = m_emojis.at(index.row());
    switch (role) {
    case EmojiRole:
        return QVariant::fromValue(emoji);
    case RecentIndexRole:
        return Dict::instance().recentEmojiIndex(emoji);
    case IsFavoriteRole:
        return Dict::instance().isFavoriteEmoji(emoji);
    case TimesUsedRole:
        return Dict::instance().timesEmojiUsed(emoji);
    case VariantEmojisRole: {
        auto familyGroup = Dict::instance().variantGroupForEmoji(emoji);
        if (familyGroup.isEmpty()) {
            familyGroup = Dict::instance().variantGroupForEmoji(Tones::removeTonesFromEmoji(emoji));
        }
        if (familyGroup.isEmpty()) {
            return QVariant::fromValue(emptyGroup);
        }
        return QVariant::fromValue(familyGroup.filtered([emoji](const Emoji &familyEmoji) {
            return emoji != familyEmoji;
        }));
    }
    default:
        return {};
    }
}

int Model::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_emojis.size();
}

QHash<int, QByteArray> Model::roleNames() const
{
    return {
        {EmojiRole, "emoji"},
        {VariantEmojisRole, "variantEmojis"},
        {RecentIndexRole, "recentIndex"},
        {IsFavoriteRole, "isFavorite"},
        {TimesUsedRole, "timesUsed"},
    };
}

#include "moc_model.cpp"
