#pragma once
#include <QAbstractListModel>
#include <QList>
#include <QString>
#include <QVariantMap>

#include <QJsonObject>
#include <QJsonArray>

struct QuestionData {
    QString id;
    QString text;
    QString keyed;
    QString domain;
    int facet;
};

class QuestionModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
public:
    explicit QuestionModel(QObject *parent = nullptr);

    enum Roles {
        IdRole = Qt::UserRole + 1,
        TextRole,
        KeyedRole,
        DomainRole,
        FacetRole
    };

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE QVariantList getAvailableLanguages() const;
    Q_INVOKABLE void loadQuestions(const QString &langCode);
    Q_INVOKABLE QVariantMap getQuestion(int index) const;
    Q_INVOKABLE QVariantList getResultsTemplate(const QString &langCode) const;
    Q_INVOKABLE QVariantList getChoices(const QString &langCode) const;
    Q_INVOKABLE QVariantMap getUiTranslations(const QString &langCode) const;

signals:
    void countChanged();

private:
    void ensureLanguagesLoaded() const;
    void ensureQuestionsLoaded() const;
    void ensureResultsLoaded() const;
    void ensureChoicesLoaded() const;
    void ensureUiTranslationsLoaded() const;

    static QJsonObject loadJsonObject(const QString &resourcePath);
    static QJsonArray loadJsonArray(const QString &resourcePath);

    QList<QuestionData> m_questions;

    mutable bool m_languagesLoaded = false;
    mutable bool m_questionsLoaded = false;
    mutable bool m_resultsLoaded = false;
    mutable bool m_choicesLoaded = false;
    mutable bool m_uiTranslationsLoaded = false;

    mutable QVariantList m_availableLanguages;
    mutable QJsonObject m_allQuestions;
    mutable QJsonObject m_allResults;
    mutable QJsonObject m_allChoices;
    mutable QJsonObject m_allUiTranslations;
};
