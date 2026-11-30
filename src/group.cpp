/*
 *    SPDX-FileCopyrightText: 2026 James Graham <james.h.graham@protonmail.com>
 *
 *    SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "group.h"
#include "emoji.h"
#include "group_p.h"

#include <QSet>

using namespace KEmoji;

class Group::GroupPrivate : public QSharedData
{
public:
    GroupPrivate()
    {
    }

    void add(const QList<Emoji> &newEmojis);
    void remove(const Emoji &emoji);
    void remove(const QString &unicodeOrCustomName);

    std::vector<Emoji> emojis;
    std::unordered_map<QString, std::vector<Emoji>::const_iterator> emojiIts;

    void reindex();

    GroupNotifier notifier;
};

void Group::GroupPrivate::add(const QList<Emoji> &newEmojis)
{
    // A group can't contain the same emoji twice.
    QList<Emoji> added;
    QSet<QString> addedIds;
    std::ranges::for_each(newEmojis, [this, &added, &addedIds](const Emoji &emoji) {
        if (emojiIts.contains(emoji.id()) || addedIds.contains(emoji.id())) {
            return;
        }
        added += emoji;
        addedIds += emoji.id();
    });
    if (added.isEmpty()) {
        return;
    }

    Q_EMIT notifier.aboutToInsert(emojis.size(), emojis.size() + added.size() - 1);
    emojis.insert(emojis.end(), added.cbegin(), added.cend());
    reindex();
    Q_EMIT notifier.inserted();
}

void Group::GroupPrivate::remove(const Emoji &emoji)
{
    remove(emoji.id());
}

void Group::GroupPrivate::remove(const QString &unicodeOrCustomName)
{
    if (!emojiIts.contains(unicodeOrCustomName)) {
        return;
    }
    const auto it = emojiIts.at(unicodeOrCustomName);
    Q_EMIT notifier.aboutToRemove(std::distance(emojis.cbegin(), it));
    emojis.erase(it);
    reindex();
    Q_EMIT notifier.removed();
}

void Group::GroupPrivate::reindex()
{
    emojiIts.clear();
    auto it = emojis.begin();
    while (it != emojis.end()) {
        emojiIts.insert({(*it).id(), it});
        ++it;
    }
}

Group::Group()
    : d(new GroupPrivate)
{
}

Group::Group(const Group &other)
    : d(other.d)
{
}

Group::~Group()
{
}

Group &Group::operator=(const Group &other)
{
    d = other.d;
    return *this;
}

void Group::add(const Emoji &emoji)
{
    d->add({emoji});
}

void Group::add(const QList<Emoji> &emojis)
{
    d->add(emojis);
}

void Group::remove(const Emoji &emoji)
{
    d->remove(emoji);
}

void Group::remove(const QString &unicodeOrCustomName)
{
    d->remove(unicodeOrCustomName);
}

Emoji Group::at(qsizetype i) const
{
    return d->emojis.at(i);
}

qsizetype Group::indexForEmoji(const Emoji &emoji) const
{
    if (!d->emojiIts.contains(emoji.id())) {
        return -1;
    }
    return std::distance(d->emojis.cbegin(), d->emojiIts.at(emoji.id()));
}

bool Group::contains(const Emoji &emoji) const
{
    return d->emojiIts.contains(emoji.id());
}

qsizetype Group::size() const
{
    return d->emojis.size();
}

Group Group::filtered(std::function<bool(const Emoji &)> filter) const
{
    Group filteredGroup;
    if (!filter) {
        filter = [](const Emoji &) {
            return true;
        };
    }
    std::ranges::for_each(d->emojis, [&filteredGroup, filter](const Emoji &emoji) {
        if (filter(emoji)) {
            filteredGroup.add(emoji);
        }
    });
    return filteredGroup;
}

void Group::sort(std::function<bool(const Emoji &, const Emoji &)> comp)
{
    if (!comp) {
        return;
    }
    Q_EMIT d->notifier.aboutToReorder();
    std::sort(d->emojis.rbegin(), d->emojis.rend(), comp);
    d->reindex();
    Q_EMIT d->notifier.reordered();
}

bool Group::isEmpty() const
{
    return d->emojis.empty();
}

bool Group::operator==(const Group &right) const
{
    return d->emojis == right.d->emojis;
}

GroupNotifier *Group::notifier() const
{
    return &d->notifier;
}

bool Group::sharesDataWith(const Group &other) const
{
    return d == other.d;
}

#include "moc_group.cpp"
#include "moc_group_p.cpp"
