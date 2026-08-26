#include "QuestionModel.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>

QuestionModel::QuestionModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int QuestionModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_questions.count();
}

QVariant QuestionModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_questions.count())
        return QVariant();

    const QuestionData &q = m_questions.at(index.row());

    switch (role) {
    case IdRole:
        return q.id;
    case TextRole:
        return q.text;
    case KeyedRole:
        return q.keyed;
    case DomainRole:
        return q.domain;
    case FacetRole:
        return q.facet;
    }

    return QVariant();
}

QHash<int, QByteArray> QuestionModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "questionId";
    roles[TextRole] = "text";
    roles[KeyedRole] = "keyed";
    roles[DomainRole] = "domain";
    roles[FacetRole] = "facet";
    return roles;
}

QJsonObject QuestionModel::loadJsonObject(const QString &resourcePath)
{
    QFile file(resourcePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open" << resourcePath << "for reading.";
        return QJsonObject();
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error in" << resourcePath << ":" << parseError.errorString();
        return QJsonObject();
    }

    if (!jsonDoc.isObject()) {
        qWarning() << resourcePath << "is not a JSON object.";
        return QJsonObject();
    }

    return jsonDoc.object();
}

QJsonArray QuestionModel::loadJsonArray(const QString &resourcePath)
{
    QFile file(resourcePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open" << resourcePath << "for reading.";
        return QJsonArray();
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error in" << resourcePath << ":" << parseError.errorString();
        return QJsonArray();
    }

    if (!jsonDoc.isArray()) {
        qWarning() << resourcePath << "is not a JSON array.";
        return QJsonArray();
    }

    return jsonDoc.array();
}

void QuestionModel::ensureLanguagesLoaded() const
{
    if (m_languagesLoaded) return;
    m_languagesLoaded = true;

    QJsonArray arr = loadJsonArray(":/qt/qml/Big5App/data/languages.json");
    m_availableLanguages = arr.toVariantList();
}

void QuestionModel::ensureQuestionsLoaded() const
{
    if (m_questionsLoaded) return;
    m_questionsLoaded = true;

    m_allQuestions = loadJsonObject(":/qt/qml/Big5App/data/questions.json");
}

void QuestionModel::ensureResultsLoaded() const
{
    if (m_resultsLoaded) return;
    m_resultsLoaded = true;

    m_allResults = loadJsonObject(":/qt/qml/Big5App/data/results.json");
}

void QuestionModel::ensureChoicesLoaded() const
{
    if (m_choicesLoaded) return;
    m_choicesLoaded = true;

    m_allChoices = loadJsonObject(":/qt/qml/Big5App/data/choices.json");
}

void QuestionModel::ensureUiTranslationsLoaded() const
{
    if (m_uiTranslationsLoaded) return;
    m_uiTranslationsLoaded = true;

    m_allUiTranslations = loadJsonObject(":/qt/qml/Big5App/data/ui_translations.json");
}

QVariantList QuestionModel::getAvailableLanguages() const
{
    ensureLanguagesLoaded();
    return m_availableLanguages;
}

void QuestionModel::loadQuestions(const QString &langCode)
{
    ensureQuestionsLoaded();

    QJsonArray langQuestions;
    if (m_allQuestions.contains(langCode) && m_allQuestions[langCode].isArray()) {
        langQuestions = m_allQuestions[langCode].toArray();
    } else if (m_allQuestions.contains("en") && m_allQuestions["en"].isArray()) {
        qWarning() << "Questions for language" << langCode << "not found. Falling back to 'en'.";
        langQuestions = m_allQuestions["en"].toArray();
    } else {
        qWarning() << "No questions found for language" << langCode << "and no English fallback.";
        return;
    }

    beginResetModel();
    m_questions.clear();
    m_questions.reserve(langQuestions.size());

    for (const QJsonValue &val : langQuestions) {
        if (!val.isObject()) continue;
        QJsonObject obj = val.toObject();

        QuestionData qData;
        qData.id = obj["id"].toString();
        qData.text = obj["text"].toString();
        qData.keyed = obj["keyed"].toString();
        qData.domain = obj["domain"].toString();
        qData.facet = obj["facet"].toInt();

        m_questions.append(qData);
    }
    endResetModel();
    emit countChanged();

    qDebug() << "Loaded" << m_questions.count() << "questions for language:" << langCode;
}

QVariantMap QuestionModel::getQuestion(int index) const
{
    if (index < 0 || index >= m_questions.count())
        return QVariantMap();

    const QuestionData &q = m_questions.at(index);
    QVariantMap map;
    map["id"] = q.id;
    map["text"] = q.text;
    map["keyed"] = q.keyed;
    map["domain"] = q.domain;
    map["facet"] = q.facet;
    return map;
}

QVariantList QuestionModel::getResultsTemplate(const QString &langCode) const
{
    ensureResultsLoaded();

    if (m_allResults.contains(langCode) && m_allResults[langCode].isArray()) {
        return m_allResults[langCode].toArray().toVariantList();
    } else if (m_allResults.contains("en") && m_allResults["en"].isArray()) {
        qWarning() << "Results for language" << langCode << "not found. Falling back to 'en'.";
        return m_allResults["en"].toArray().toVariantList();
    }

    return QVariantList();
}

QVariantList QuestionModel::getChoices(const QString &langCode) const
{
    ensureChoicesLoaded();

    QJsonObject langChoices;
    if (m_allChoices.contains(langCode) && m_allChoices[langCode].isObject()) {
        langChoices = m_allChoices[langCode].toObject();
    } else if (m_allChoices.contains("en") && m_allChoices["en"].isObject()) {
        langChoices = m_allChoices["en"].toObject();
    } else {
        return QVariantList{"1", "2", "3", "4", "5"};
    }

    QJsonArray plusArr = langChoices["plus"].toArray();
    QVariantList texts;
    texts.reserve(plusArr.size());
    for (const QJsonValue &v : plusArr) {
        texts.append(v.toObject()["text"].toString());
    }
    return texts.isEmpty() ? QVariantList{"1", "2", "3", "4", "5"} : texts;
}

QVariantMap QuestionModel::getUiTranslations(const QString &langCode) const
{
    ensureUiTranslationsLoaded();

    if (m_allUiTranslations.contains(langCode) && m_allUiTranslations[langCode].isObject()) {
        return m_allUiTranslations[langCode].toObject().toVariantMap();
    } else if (m_allUiTranslations.contains("en") && m_allUiTranslations["en"].isObject()) {
        return m_allUiTranslations["en"].toObject().toVariantMap();
    }

    return QVariantMap();
}
