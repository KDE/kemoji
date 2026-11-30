/*
    SPDX-FileCopyrightText: 2022 Weng Xuetian <wegnxt@gmail.com>
    SPDX-FileCopyrightText: 2025 James Graham <james.h.graham@protonmail.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "dict.h"

#include "category.h"
#include "emoji.h"
#include "emojidata_p.h"
#include "group.h"
#include "tones.h"
#include "unicodeUtils_p.h"
#include <qloggingcategory.h>

using namespace Qt::Literals::StringLiterals;
using namespace KEmoji;

Dict::Dict(QObject *parent)
    : QObject(parent)
    , m_categoriesModel(new CategoriesModel(this))
{
    // Create the groups upfront so that models can follow them from the start.
    for (const auto &category : {Categories::All,
                                 Categories::Recent,
                                 Categories::Favorite,
                                 Categories::Smileys,
                                 Categories::People,
                                 Categories::Animals,
                                 Categories::Food,
                                 Categories::Travel,
                                 Categories::Activities,
                                 Categories::Objects,
                                 Categories::Symbols,
                                 Categories::Flags}) {
        m_categoryGroups[category] = Group();
    }
    m_categoriesModel->addCategory(
        {Categories::Recent, i18nc("Emoji Category", "Recent"), "document-open-recent-symbolic"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Favorite, i18nc("Emoji Category", "Favorite"), "favorite"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::All, i18nc("Emoji Category", "All"), "view-list-icons"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Smileys, i18nc("Emoji Category", "Smileys and Emotion"), "smiley"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::People, i18nc("Emoji Category", "People and Body"), "user"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Animals, i18nc("Emoji Category", "Animals and Nature"), "animal"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Food, i18nc("Emoji Category", "Food and Drink"), "food"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Travel, i18nc("Emoji Category", "Travel and Places"), "globe"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Activities, i18nc("Emoji Category", "Activities"), "games-highscores"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Objects, i18nc("Emoji Category", "Objects"), "object"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Symbols, i18nc("Emoji Category", "Symbols"), "checkmark-symbolic"_L1, Categories::CategoryType::Emoji});
    m_categoriesModel->addCategory({Categories::Flags, i18nc("Emoji Category", "Flags"), "flag"_L1, Categories::CategoryType::Emoji});

    connect(&EmojiData::instance(), &EmojiData::loadingChanged, this, [this]() {
        if (!EmojiData::instance().loading()) {
            addEmojiToRecentFavorite(EmojiData::instance().recentEmojis());
            // Add some default favorite emojis for someone who doesn't have any yet
            auto &favoriteGroup = m_categoryGroups[Categories::Favorite];
            favoriteGroup.add(Emoji(u"👍"_s));
            favoriteGroup.add(Emoji(u"👎"_s));
            favoriteGroup.add(Emoji(u"😄"_s));
            favoriteGroup.add(Emoji(u"🎉"_s));
            favoriteGroup.add(Emoji(u"❤️"_s));
        }
        Q_EMIT loadingChanged();
    });
    connect(&EmojiData::instance(), &EmojiData::emojisAdded, this, &Dict::addEmojisToCategories);
    connect(&EmojiData::instance(), &EmojiData::emojiHistoryChanged, this, &Dict::emojiHistoryChanged);
    connect(&EmojiData::instance(), &EmojiData::emojiHistoryChanged, this, &Dict::addEmojiToRecentFavorite);
}

Dict &Dict::instance()
{
    static Dict _instance;
    return _instance;
}

bool Dict::loading() const
{
    return EmojiData::instance().loading();
}

void Dict::addEmojisToCategories(QStringList emojis)
{
    QList<Categories::Id> updatedCategories;

    // Add the emojis in batches, updating the models for every single one is too slow.
    QList<Emoji> allEmojis;
    std::unordered_map<Categories::Id, QList<Emoji>> categoryEmojis;
    std::ranges::for_each(emojis, [&allEmojis, &categoryEmojis](const QString &unicodeOrCustomName) {
        const auto emoji = Emoji(unicodeOrCustomName);
        allEmojis += emoji;
        categoryEmojis[emoji.category()] += emoji;
    });

    const auto previousSize = m_categoryGroups[Categories::All].size();
    m_categoryGroups[Categories::All].add(allEmojis);
    if (m_categoryGroups[Categories::All].size() != previousSize) {
        updatedCategories += Categories::All;
    }
    for (const auto &[category, newEmojis] : categoryEmojis) {
        m_categoryGroups[category].add(newEmojis);
        updatedCategories += category;
    }

    std::ranges::for_each(allEmojis, [this](const Emoji &emoji) {
        const auto tonelessEmoji = Tones::removeTonesFromEmoji(emoji);
        if (!m_categoryGroups[Categories::All].contains(tonelessEmoji)) {
            return;
        }
        if (tonelessEmoji == emoji) {
            return;
        }
        if (m_variantGroups.contains(tonelessEmoji.id())) {
            auto &group = m_variantGroups[tonelessEmoji.id()];
            group.add(emoji);
        } else {
            Group group;
            group.add(tonelessEmoji);
            group.add(emoji);
            m_variantGroups[tonelessEmoji.id()] = group;
        }
    });
    Q_EMIT emojisChanged(updatedCategories);
}

void Dict::addEmojiToRecentFavorite(QStringList emojis)
{
    QList<Categories::Id> changed;
    bool resortFavorites = false;

    std::ranges::for_each(emojis, [this, &changed, &resortFavorites](const QString &unicodeOrCustomName) {
        const auto emoji = Emoji(unicodeOrCustomName);
        if (!emoji.isValid()) {
            return;
        }

        const auto recentIndex = EmojiData::instance().recentIndex(emoji.id());
        if (recentIndex != -1 && !m_categoryGroups[Categories::Recent].contains(emoji)) {
            m_categoryGroups[Categories::Recent].add(emoji);
            changed += Categories::Recent;
        } else if (recentIndex == -1 && m_categoryGroups[Categories::Recent].contains(emoji)) {
            m_categoryGroups[Categories::Recent].remove(emoji);
            changed += Categories::Recent;
        }
        if (EmojiData::instance().isFavorite(emoji.id()) && !m_categoryGroups[Categories::Favorite].contains(emoji)) {
            m_categoryGroups[Categories::Favorite].add(emoji);
            changed += Categories::Favorite;
        } else if (!EmojiData::instance().isFavorite(emoji.id()) && m_categoryGroups[Categories::Favorite].contains(emoji)) {
            m_categoryGroups[Categories::Favorite].remove(emoji);
            changed += Categories::Favorite;
        }
        if (!resortFavorites && (m_categoryGroups[Categories::Favorite].contains(emoji) || changed.contains(Categories::Favorite))) {
            resortFavorites = true;
        }
    });

    if (resortFavorites) {
        m_categoryGroups[Categories::Favorite].sort([this](const Emoji &leftEmoji, const Emoji &rightEmoji) {
            return timesEmojiUsed(leftEmoji) < timesEmojiUsed(rightEmoji);
        });
    }
    if (!changed.isEmpty()) {
        Q_EMIT emojisChanged(changed);
    }
}

const Group Dict::emojis() const
{
    return m_categoryGroups.at(Categories::All);
}

const Group Dict::variantGroupForEmoji(const Emoji &emoji) const
{
    if (!m_variantGroups.contains(emoji.id())) {
        return emptyGroup;
    }
    return m_variantGroups.at(emoji.id());
}

bool Dict::emojiSupportedByFont(const Emoji &emoji, const QFont &font) const
{
    return KUnicode::unicodeSupportedByFont(emoji.unicode(), font);
}

// const QList<CategoryData> &Dict::categories() const
// {
//     return m_categories;
// }

QAbstractListModel *Dict::categoryModel() const
{
    return m_categoriesModel;
}

const Group Dict::categoryGroup(Categories::Id category) const
{
    if (!m_categoryGroups.contains(category)) {
        return emptyGroup;
    }
    return m_categoryGroups.at(category);
}

bool Dict::isRecentEmoji(const QString &emoji) const
{
    return EmojiData::instance().isRecent(emoji);
}

int Dict::recentEmojiIndex(const KEmoji::Emoji &emoji) const
{
    return EmojiData::instance().recentIndex(emoji.id());
}

bool Dict::isFavoriteEmoji(const Emoji &emoji) const
{
    return EmojiData::instance().isFavorite(emoji.id());
}

int Dict::timesEmojiUsed(const KEmoji::Emoji &emoji) const
{
    return EmojiData::instance().timesUsed(emoji.id());
}

void Dict::emojiUsed(const Emoji &emoji)
{
    if (!m_categoryGroups[Categories::All].contains(emoji)) {
        return;
    }

    EmojiData::instance().emojiUsed(emoji.id());
}

bool Dict::registerCategory(const Categories::Id &id, const QString &name, const QString &iconName)
{
    if (id.isEmpty() || m_categoriesModel->hasCategory(id)) {
        return false;
    }
    m_categoryGroups[id] = Group();
    m_categoriesModel->addCategory({id, name, iconName, Categories::CategoryType::Custom});
    return true;
}

bool Dict::unregisterCategory(const Categories::Id &id)
{
    if (!m_categoriesModel->hasCategory(id) || m_categoriesModel->category(id).type != Categories::CategoryType::Custom) {
        return false;
    }

    // Collect the names first as unregistering modifies the group.
    const auto group = categoryGroup(id);
    QStringList names;
    for (qsizetype i = 0; i < group.size(); ++i) {
        names += group.at(i).id();
    }
    std::ranges::for_each(names, [this](const QString &name) {
        unregisterCustomEmoji(name);
    });

    m_categoryGroups.erase(id);
    m_categoriesModel->removeCategory(id);
    return true;
}

bool Dict::registerCustomEmoji(const QUrl &source, const QString &name, Categories::Id category)
{
    // These categories are managed by the dictionary itself.
    if (category == Categories::All || category == Categories::Recent || category == Categories::Favorite) {
        return false;
    }
    if (!m_categoriesModel->hasCategory(category)) {
        return false;
    }
    // Drop a previous registration so that no group keeps the outdated emoji.
    const Emoji existing(name);
    if (existing.isCustom() && (existing.source() != source || existing.category() != category)) {
        if (!EmojiData::instance().validCustomSource(source)) {
            return false;
        }
        unregisterCustomEmoji(name);
    }
    if (!EmojiData::instance().registerCustomEmoji(source, name, category)) {
        return false;
    }
    // The history may already contain this emoji from an earlier run.
    addEmojiToRecentFavorite({name});
    return true;
}

bool Dict::unregisterCustomEmoji(const QString &name)
{
    const Emoji emoji(name);
    if (!emoji.isCustom()) {
        return false;
    }
    const auto category = emoji.category();
    if (!EmojiData::instance().unregisterCustomEmoji(name)) {
        return false;
    }

    QList<Categories::Id> changed;
    for (const auto &id : {Categories::All, Categories::Recent, Categories::Favorite, category}) {
        auto &group = m_categoryGroups[id];
        if (group.contains(emoji)) {
            group.remove(emoji);
            changed += id;
        }
    }
    Q_EMIT emojisChanged(changed);
    return true;
}

void Dict::clearHistory()
{
    EmojiData::instance().clearHistory();
}

QString Dict::nameForCategory(Categories::Id category)
{
    return m_categoriesModel->category(category).name;
}

QString Dict::iconNameForCategory(Categories::Id category)
{
    return m_categoriesModel->category(category).icon;
}

int CategoriesModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_categories.size();
}

QVariant CategoriesModel::data(const QModelIndex &index, int role) const
{
    if (!checkIndex(index, QAbstractItemModel::CheckIndexOption::IndexIsValid | QAbstractItemModel::CheckIndexOption::ParentIsInvalid)) {
        return {};
    }

    const auto &category = m_categories.at(index.row());
    switch (role) {
    case NameRole:
        return category.name;
    case IdRole:
        return category.id;
    case IconNameRole:
        return category.icon;
    case TypeRole:
        return category.type;
    default:
        return {};
    }
}

QHash<int, QByteArray> CategoriesModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {IdRole, "categoryId"},
        {IconNameRole, "iconName"},
        {TypeRole, "type"},
    };
}

CategoryData CategoriesModel::category(const Categories::Id &id) const
{
    const auto it = std::ranges::find_if(m_categories, [id](const auto &it) {
        return it.id == id;
    });

    if (it == m_categories.end()) {
        return {};
    }
    return *it;
}

void CategoriesModel::removeCategory(const Categories::Id &id)
{
    const auto it = std::ranges::find_if(m_categories, [id](const auto &it) {
        return it.id == id;
    });

    if (it == m_categories.end()) {
        return;
    }

    const auto index = std::distance(m_categories.begin(), it);
    beginRemoveRows({}, index, index);
    m_categories.removeAt(index);
    endRemoveRows();
}

bool CategoriesModel::hasCategory(const Categories::Id &id) const
{
    const auto it = std::ranges::find_if(m_categories, [id](const auto &it) {
        return it.id == id;
    });

    return it != m_categories.end();
}

void CategoriesModel::addCategory(const CategoryData &data)
{
    beginInsertRows({}, rowCount(), rowCount());
    m_categories += data;
    endInsertRows();
}

#include "moc_dict.cpp"
