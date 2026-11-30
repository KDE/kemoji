// SPDX-FileCopyrightText: 2026 James Graham <james.h.graham@protonmail.com>
// SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

#include "category.h"
#include <QFont>
#include <QFontDatabase>
#include <QObject>
#include <QSignalSpy>
#include <QTest>

#include <KEmoji/Category>
#include <KEmoji/Dict>
#include <KEmoji/Model>
#include <KEmoji/SortFilterModel>

using namespace KEmoji;
using namespace Qt::StringLiterals;

class DictTest : public QObject
{
    Q_OBJECT

private:
    QString customEmojiName = u"Konqi"_s;
    QUrl customImageFile = QUrl::fromLocalFile(u"%1/360px-Mascot_konqi.png"_s.arg(DATA_DIR));
    QUrl localTextFile = QUrl::fromLocalFile(u"%1/text_file.txt"_s.arg(DATA_DIR));
    QUrl remoteFile = QUrl(u"https://kde.org"_s);

private Q_SLOTS:
    void initTestCase();

    void loadTest();
    void categoriesTest();
    void emojiUsedTest();
    void customCategoryTest();
    void glyphAvailableTest();

    void cleanupTestCase();
};

void DictTest::initTestCase()
{
    const auto &dict = Dict::instance();

    QSignalSpy spy(&dict, &Dict::loadingChanged);
    while (dict.loading()) {
        QVERIFY(spy.wait(5000));
    }
}

void DictTest::loadTest()
{
    const auto &dict = Dict::instance();

    QCOMPARE(dict.loading(), false);
    QCOMPARE(dict.categoryGroup(Categories::All), dict.emojis());
}

// These categories should all be populated.
void DictTest::categoriesTest()
{
    const auto &dict = Dict::instance();
    QCOMPARE(dict.categoryGroup(Categories::Smileys).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::People).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Animals).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Food).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Travel).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Activities).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Objects).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Symbols).isEmpty(), false);
    QCOMPARE(dict.categoryGroup(Categories::Flags).isEmpty(), false);
}

void DictTest::emojiUsedTest()
{
    auto &dict = Dict::instance();
    dict.clearHistory();

    const auto emoji1 = u"😀"_s;
    const auto emoji2 = u"😶‍🌫️"_s;
    QCOMPARE(dict.isRecentEmoji(emoji1), false);
    QCOMPARE(dict.recentEmojiIndex(emoji1), -1);
    QCOMPARE(dict.timesEmojiUsed(emoji1), 0);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji1), false);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji1), false);
    QCOMPARE(dict.isRecentEmoji(emoji2), false);
    QCOMPARE(dict.recentEmojiIndex(emoji2), -1);
    QCOMPARE(dict.timesEmojiUsed(emoji2), 0);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Recent).size(), 0);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).size(), 5);

    dict.emojiUsed(emoji1);
    QCOMPARE(dict.isRecentEmoji(emoji1), true);
    QCOMPARE(dict.recentEmojiIndex(emoji1), 0);
    QCOMPARE(dict.timesEmojiUsed(emoji1), 1);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji1), true);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji1), false);
    QCOMPARE(dict.isRecentEmoji(emoji2), false);
    QCOMPARE(dict.recentEmojiIndex(emoji2), -1);
    QCOMPARE(dict.timesEmojiUsed(emoji2), 0);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Recent).size(), 1);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).size(), 5);

    dict.emojiUsed(emoji1);
    dict.emojiUsed(emoji1);
    dict.emojiUsed(emoji1);
    dict.emojiUsed(emoji1);
    QCOMPARE(dict.isRecentEmoji(emoji1), true);
    QCOMPARE(dict.recentEmojiIndex(emoji1), 0);
    QCOMPARE(dict.timesEmojiUsed(emoji1), 5);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji1), true);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji1), true);
    QCOMPARE(dict.isRecentEmoji(emoji2), false);
    QCOMPARE(dict.recentEmojiIndex(emoji2), -1);
    QCOMPARE(dict.timesEmojiUsed(emoji2), 0);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Recent).size(), 1);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).size(), 6);

    dict.emojiUsed(emoji2);
    QCOMPARE(dict.isRecentEmoji(emoji1), true);
    QCOMPARE(dict.recentEmojiIndex(emoji1), 1);
    QCOMPARE(dict.timesEmojiUsed(emoji1), 5);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji1), true);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji1), true);
    QCOMPARE(dict.isRecentEmoji(emoji2), true);
    QCOMPARE(dict.recentEmojiIndex(emoji2), 0);
    QCOMPARE(dict.timesEmojiUsed(emoji2), 1);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji2), true);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Recent).size(), 2);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).size(), 6);

    dict.emojiUsed(emoji1);
    QCOMPARE(dict.isRecentEmoji(emoji1), true);
    QCOMPARE(dict.recentEmojiIndex(emoji1), 0);
    QCOMPARE(dict.timesEmojiUsed(emoji1), 6);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji1), true);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji1), true);
    QCOMPARE(dict.isRecentEmoji(emoji2), true);
    QCOMPARE(dict.recentEmojiIndex(emoji2), 1);
    QCOMPARE(dict.timesEmojiUsed(emoji2), 1);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji2), true);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Recent).size(), 2);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).size(), 6);

    dict.clearHistory();
    QCOMPARE(dict.isRecentEmoji(emoji1), false);
    QCOMPARE(dict.recentEmojiIndex(emoji1), -1);
    QCOMPARE(dict.timesEmojiUsed(emoji1), 0);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji1), false);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji1), false);
    QCOMPARE(dict.isRecentEmoji(emoji2), false);
    QCOMPARE(dict.recentEmojiIndex(emoji2), -1);
    QCOMPARE(dict.timesEmojiUsed(emoji2), 0);
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).contains(emoji2), false);
    QCOMPARE(dict.categoryGroup(Categories::Recent).size(), 0);
    QCOMPARE(dict.categoryGroup(Categories::Favorite).size(), 5);
}

void DictTest::customCategoryTest()
{
    auto &dict = Dict::instance();
    const auto category = u"custom"_s;
    const auto categories = dict.categoryModel();
    const auto categoryCount = categories->rowCount();

    SortFilterModel model;

    QCOMPARE(dict.registerCustomEmoji(customImageFile, customEmojiName, category), false);
    QCOMPARE(dict.registerCategory(QString(), u"Custom"_s, u"smiley"_s), false);
    QCOMPARE(dict.registerCategory(Categories::Smileys, u"Custom"_s, u"smiley"_s), false);
    QCOMPARE(dict.registerCategory(category, u"Custom"_s, u"smiley"_s), true);
    QCOMPARE(dict.registerCategory(category, u"Custom"_s, u"smiley"_s), false);
    QCOMPARE(categories->rowCount(), categoryCount + 1);
    QCOMPARE(dict.nameForCategory(category), u"Custom"_s);

    QCOMPARE(dict.registerCustomEmoji(customImageFile, customEmojiName, Categories::All), false);
    QCOMPARE(dict.registerCustomEmoji(customImageFile, customEmojiName, category), true);
    QCOMPARE(dict.categoryGroup(category).size(), 1);
    model.setCurrentCategory(category);

    Model categoryModel;
    categoryModel.setEmojis(dict.categoryGroup(category));
    Model recentModel;
    recentModel.setEmojis(dict.categoryGroup(Categories::Recent));
    dict.emojiUsed(Emoji(customEmojiName));
    QCOMPARE(dict.categoryGroup(Categories::Recent).contains(Emoji(customEmojiName)), true);
    const auto recentCount = recentModel.rowCount();

    QCOMPARE(dict.unregisterCategory(Categories::Smileys), false);
    QCOMPARE(dict.unregisterCategory(category), true);
    QCOMPARE(dict.unregisterCategory(category), false);
    QCOMPARE(categories->rowCount(), categoryCount);
    QCOMPARE(dict.categoryGroup(category).isEmpty(), true);
    QCOMPARE(Emoji(customEmojiName).isValid(), false);
    QCOMPARE(dict.categoryGroup(Categories::All).contains(Emoji(customEmojiName)), false);
    QCOMPARE(model.currentCategory(), Categories::All);
    QCOMPARE(categoryModel.rowCount(), 0);
    QCOMPARE(recentModel.rowCount(), recentCount - 1);
}

void DictTest::glyphAvailableTest()
{
    auto emoji = Emoji(u"😀"_s);
    bool hasEmojiFont = std::ranges::any_of(QFontDatabase::families(), [](const QString &family) {
        return family.contains(u"emoji", Qt::CaseInsensitive);
    });

    if (hasEmojiFont) {
#ifdef Q_OS_WINDOWS
        QFont emojiFont(u"Segoe UI Emoji"_s);
#else
        QFont emojiFont(u"emoji"_s);
#endif
        QCOMPARE(Dict::instance().emojiSupportedByFont(emoji, emojiFont), true);
    }

    auto noFont = QFont();
    QCOMPARE(Dict::instance().emojiSupportedByFont(emoji, noFont), false);
}

void DictTest::cleanupTestCase()
{
    // If a test fails make sure all settings data is removed.
    Dict::instance().unregisterCustomEmoji(customEmojiName);
    Dict::instance().clearHistory();
}

QTEST_MAIN(DictTest)
#include "dicttest.moc"
