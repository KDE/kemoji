/*
    SPDX-FileCopyrightText: 2022 Weng Xuetian <wegnxt@gmail.com>
    SPDX-FileCopyrightText: 2025 James Graham <james.h.graham@protonmail.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <QAbstractListModel>
#include <QObject>

#include "category.h"
#include "kemoji_export.h"

#include "emoji.h"
#include "group.h"

namespace KEmoji
{

struct CategoryData {
    Categories::Id id;
    QString name;
    QString icon;
    Categories::CategoryType type;
};

class CategoriesModel : public QAbstractListModel
{
    Q_OBJECT

    using QAbstractListModel::QAbstractListModel;

public:
    enum Roles {
        NameRole = Qt::DisplayRole,
        IdRole = Qt::UserRole + 1,
        IconNameRole,
        TypeRole,
    };
    Q_ENUM(Roles)

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addCategory(const CategoryData &data);
    CategoryData category(const Categories::Id &id) const;
    void removeCategory(const Categories::Id &id);
    bool hasCategory(const Categories::Id &id) const;

private:
    QList<CategoryData> m_categories;
};

/*!
 * \class KEmoji::Dict
 * \inmodule KEmoji
 *
 * \brief A class to provide an emoji dictionary.
 *
 * The dictionary manages the list emojis as standardized by unicode (current version
 * is 16.0).
 *
 * \c Dict is available as singleton so that the emoji lists and tracking remain
 * common. To use the \c Dict just obtain the static reference as follows then call
 * the functions as normal:
 *
 * \code
 * auto dict = KEmoji::Dict::instance();
 * auto emojis = dict.emojis();
 * \endcode
 *
 * The dictionary also provides groups of related \c KEmoji::Emoji as \c KEmoji::EmojiGroup.
 * Currently groups exist for categories and an emoji with all its tones.
 *
 * The dictionary also facilitates the tracking of recent and favorite emojis. By
 * calling \c ::emojiUsed() whenever a \c KEmoji::Emoji is used the dict track both
 * the number of times it is used (for favorites) and an ordered list of when they
 * were used for recent emojis.
 *
 * \sa KEmoji::Emoji, KEmoji::EmojiGroup, ::emojiUsed()
 */
class KEMOJI_EXPORT Dict : public QObject
{
    Q_OBJECT

    /*!
     * \property KEmoji::Dict::emojis
     * \brief The full list of \c KEmoji::Emoji.
     */
    Q_PROPERTY(KEmoji::Group emojis READ emojis CONSTANT)

    /*!
     * \property KEmoji::Dict::categoryModel
     * \brief A model containing all categories in use.
     */
    Q_PROPERTY(QAbstractListModel *categoryModel READ categoryModel CONSTANT)

public:
    static Dict &instance();

    /*!
     * \brief Whether the base unicode data is being loaded.
     */
    bool loading() const;

    /*!
     * \brief Return the full list of \c KEmoji::Emoji.
     *
     * The list is returned as a const reference.
     *
     * This list is completely unfiltered so includes tones.
     *
     * \sa KEmoji::Emoji
     */
    const Group emojis() const;

    /*!
     * \brief Return the \c KEmoji::EmojiGroup for the given \c KEmoji::Emoji.
     *
     * If the given emoji has no group an empty group will be returned.
     *
     * Currently the groups are only for families made up of a base emoji and its
     * tones. Each group is referenced to the neutral emoji of the group (i.e. the
     * version without any tone).
     *
     * \sa KEmoji::Emoji, KEmoji::EmojiGroup
     */
    const Group variantGroupForEmoji(const Emoji &emoji) const;

    /*!
     * \brief Whether the given \c KEmoji::Emoji is supported by the given \c QFont.
     *
     * \sa KEmoji::Emoji, QFont
     */
    Q_INVOKABLE [[nodiscard]] bool emojiSupportedByFont(const Emoji &emoji, const QFont &font) const;

    // /*!
    //  * \brief Return the full list of \c KEmoji::Categories::Category in use.
    //  *
    //  * The list represents all the categories currently available.
    //  *
    //  * \sa KEmoji::Categories::Category
    //  */
    // [[nodiscard]] const QList<CategoryData> &categories() const;

    /*!
     * \brief Return a \c QRangeModel containing all \c KEmoji::Categories::Category in use.
     *
     * The model represents all the categories currently available.
     *
     * \sa KEmoji::Categories::Category, QRangeModel
     */
    [[nodiscard]] QAbstractListModel *categoryModel() const;

    /*!
     * \brief Returns a \c KEmoji::EmojiGroup for the given \c KEmoji::Categories::Category.
     *
     * \sa KEmoji::EmojiGroup, KEmoji::Categories::Category
     */
    Q_INVOKABLE const Group categoryGroup(Categories::Id category) const;

    /*!
     * \brief Whether the given \c KEmoji::Emoji is a recent emoji.
     *
     * The string should be the unicode representation of the emoji for a standard
     * unicode emoji. For a custom emoji the name string the emoji is registered
     * under should be passed.
     */
    bool isRecentEmoji(const QString &emoji) const;

    /*!
     * \brief Return the index of the given \c KEmoji::Emoji in the recent emojis list.
     *
     * Will return -1 if the \c KEmoiji::Emoji is not in the recent emojis list.
     *
     * \sa KEmoji::Emoji
     */
    int recentEmojiIndex(const Emoji &emoji) const;

    /*!
     * \brief Whether the given \c KEmoji::Emoji is a favorite emoji.
     *
     * The string should be the unicode representation of the emoji for a standard
     * unicode emoji. For a custom emoji the name string the emoji is registered
     * under should be passed.
     */
    bool isFavoriteEmoji(const Emoji &emoji) const;

    /*!
     * \brief Return the number of times the given \c KEmoji::Emoji has been used.
     *
     * 0 if never used.
     *
     * \sa KEmoji::Emoji
     */
    int timesEmojiUsed(const Emoji &emoji) const;

    /*!
     * \brief Tell the dictionary the given \c KEmoji::Emoji has been used.
     *
     * Calling this whenever a \c KEmoji::Emoji updates the recent and favorite
     * emojis.
     *
     * The \c KEmoji::Emoji is placed at the start of the recent emoji list.
     *
     * The \c KEmoji::Emoji has the number of times used incremented by 1.
     *
     * \sa KEmoji::Emoji
     */
    Q_INVOKABLE void emojiUsed(const Emoji &emoji);

    /*!
     * \brief Register a custom category.
     *
     * Categories are not stored, they have to be registered on each start.
     *
     * \param id The unique id of the category.
     * \param name The user visible name of the category.
     * \param iconName The icon name of the category.
     *
     * Returns \c false if the id is empty or already in use.
     */
    Q_INVOKABLE bool registerCategory(const Categories::Id &id, const QString &name, const QString &iconName);

    /*!
     * \brief Unregister a custom category.
     *
     * All custom emojis in the category are unregistered as well.
     *
     * Returns \c false if there is no custom category with the given id. The
     * standard categories cannot be unregistered.
     */
    Q_INVOKABLE bool unregisterCategory(const Categories::Id &id);

    /*!
     * \brief Register a custom emoji.
     *
     * The source \c QUrl and name must be registered before they will be recognized.
     *
     * \param source The \c QUrl of the image containing the custom emoji. Any URL
     * is accepted, it is up to the client to be able to load it, e.g. using an image
     * provider. Local files have to be images.
     * \param name The name of the custom emoji as a \c QString.
     * \param category The id of the category this emoji should be added to. Must be registered before, if it's not a standard one.
     * \c All, \c Recent and \c Favorite are not allowed.
     *
     * \warning Custom Emojis must not share a name with any existing emoji. If they do
     * there will be a clash and anytime the name is set of the unicode emoji it will
     * be overridden by the custom version.
     */
    Q_INVOKABLE bool registerCustomEmoji(const QUrl &source, const QString &name, Categories::Id category);

    /*!
     * \brief Unregister a custom emoji.
     *
     * If the given name is a registered custom emoji it is removed from all groups
     * of the dictionary and can no longer be used.
     *
     * \warning All existing custom emojis with the unregistered name will still
     * be valid as they are populated the protections only exist on \c KEmoji::Emoji
     * creation. The user must manage existing custom emoji instances.
     */
    Q_INVOKABLE bool unregisterCustomEmoji(const QString &name);

    /*!
     * \brief Clear the emoji usage history.
     *
     * This will leave recent and favorite emojis empty.
     */
    Q_INVOKABLE void clearHistory();

    /*!
     * \brief Return the name of the given category.
     */
    QString nameForCategory(Categories::Id category);

    /*!
     * \brief Return the icon of the given category.
     */
    QString iconNameForCategory(Categories::Id category);

Q_SIGNALS:
    /*!
     * \brief Emitted whenever loading changes.
     *
     * \sa ::loading()
     */
    void loadingChanged();

    /*!
     * \brief Emitted whenever emojis are added or removed from categories.
     *
     * The categories list contains all categories from which an emoji was added
     * or removed.
     */
    void emojisChanged(QList<Categories::Id> categorys);

    /*!
     * \brief Emitted whenever the emoji is history is changed.
     */
    void emojiHistoryChanged();

private:
    explicit Dict(QObject *parent = nullptr);

    void addEmojisToCategories(QStringList emojis);
    void addEmojiToRecentFavorite(QStringList emojis);
    std::unordered_map<QString, Group> m_variantGroups;
    std::unordered_map<Categories::Id, Group> m_categoryGroups;
    CategoriesModel *m_categoriesModel;
};

}
