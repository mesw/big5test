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

QVariantList QuestionModel::getAvailableLanguages() const
{
    QFile file(":/qt/qml/Big5App/data/languages.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QVariantList();
    }
    QByteArray fileData = file.readAll();
    file.close();

    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData);
    if (jsonDoc.isArray()) {
        return jsonDoc.array().toVariantList();
    }
    return QVariantList();
}

void QuestionModel::loadQuestions(const QString &langCode)
{
    QFile file(":/qt/qml/Big5App/data/questions.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open questions.json for reading.";
        return;
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error:" << parseError.errorString();
        return;
    }

    if (!jsonDoc.isObject()) {
        qWarning() << "questions.json is not a JSON object.";
        return;
    }

    QJsonObject allQuestions = jsonDoc.object();
    QJsonArray langQuestions;
    if (allQuestions.contains(langCode) && allQuestions[langCode].isArray()) {
        langQuestions = allQuestions[langCode].toArray();
    } else if (allQuestions.contains("en") && allQuestions["en"].isArray()) {
        qWarning() << "Questions for language" << langCode << "not found. Falling back to 'en'.";
        langQuestions = allQuestions["en"].toArray();
    } else {
        qWarning() << "No questions found for language" << langCode << "and no English fallback.";
        return;
    }

    beginResetModel();
    m_questions.clear();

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
    QFile file(":/qt/qml/Big5App/data/results.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open results.json for reading.";
        return QVariantList();
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error in results:" << parseError.errorString();
        return QVariantList();
    }

    if (!jsonDoc.isObject()) {
        qWarning() << "results.json is not a JSON object.";
        return QVariantList();
    }

    QJsonObject allResults = jsonDoc.object();
    if (allResults.contains(langCode) && allResults[langCode].isArray()) {
        return allResults[langCode].toArray().toVariantList();
    } else if (allResults.contains("en") && allResults["en"].isArray()) {
        qWarning() << "Results for language" << langCode << "not found. Falling back to 'en'.";
        return allResults["en"].toArray().toVariantList();
    }

    return QVariantList();
}

QVariantList QuestionModel::getChoices(const QString &langCode) const
{
    QFile file(":/qt/qml/Big5App/data/choices.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QVariantList();
    }
    QByteArray fileData = file.readAll();
    file.close();

    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData);
    if (!jsonDoc.isObject()) return QVariantList();

    QJsonObject allChoices = jsonDoc.object();
    QJsonObject langChoices;
    
    if (allChoices.contains(langCode) && allChoices[langCode].isObject()) {
        langChoices = allChoices[langCode].toObject();
    } else if (allChoices.contains("en") && allChoices["en"].isObject()) {
        langChoices = allChoices["en"].toObject();
    } else {
        return QVariantList{"1", "2", "3", "4", "5"};
    }

    QJsonArray plusArr = langChoices["plus"].toArray();
    QVariantList texts;
    for (const QJsonValue &v : plusArr) {
        texts.append(v.toObject()["text"].toString());
    }
    return texts.isEmpty() ? QVariantList{"1", "2", "3", "4", "5"} : texts;
}

QVariantMap QuestionModel::getUiTranslations(const QString &langCode) const
{
    QFile file(":/qt/qml/Big5App/data/ui_translations.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QVariantMap();
    }
    QByteArray fileData = file.readAll();
    file.close();

    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData);
    if (!jsonDoc.isObject()) return QVariantMap();

    QJsonObject allUi = jsonDoc.object();
    if (allUi.contains(langCode) && allUi[langCode].isObject()) {
        return allUi[langCode].toObject().toVariantMap();
    } else if (allUi.contains("en") && allUi["en"].isObject()) {
        return allUi["en"].toObject().toVariantMap();
    }

    return QVariantMap();
}
