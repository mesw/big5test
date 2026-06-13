#include "TestController.h"
#include <QVariant>
#include <QDebug>
#include <QSettings>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

TestController::TestController(QObject *parent)
    : QObject(parent)
{
    loadProgress();
}

int TestController::currentQuestionIndex() const
{
    return m_currentQuestionIndex;
}

void TestController::setCurrentQuestionIndex(int index)
{
    if (m_currentQuestionIndex != index) {
        m_currentQuestionIndex = index;
        emit currentQuestionIndexChanged();
    }
}

bool TestController::testCompleted() const
{
    return m_testCompleted;
}

void TestController::saveProgress()
{
    QSettings settings;
    settings.setValue("currentQuestionIndex", m_currentQuestionIndex);
    settings.setValue("testCompleted", m_testCompleted);

    QJsonArray answersArray;
    for (const Answer &ans : m_answers) {
        QJsonObject obj;
        obj["domain"] = ans.domain;
        obj["facet"] = ans.facet;
        obj["score"] = ans.score;
        answersArray.append(obj);
    }
    
    QJsonDocument doc(answersArray);
    settings.setValue("answers", QString::fromUtf8(doc.toJson(QJsonDocument::Compact)));
}

void TestController::loadProgress()
{
    QSettings settings;
    m_currentQuestionIndex = settings.value("currentQuestionIndex", 0).toInt();
    m_testCompleted = settings.value("testCompleted", false).toBool();

    QString answersJson = settings.value("answers", "").toString();
    if (!answersJson.isEmpty()) {
        QJsonDocument doc = QJsonDocument::fromJson(answersJson.toUtf8());
        if (doc.isArray()) {
            QJsonArray arr = doc.array();
            m_answers.clear();
            for (const QJsonValue &val : arr) {
                QJsonObject obj = val.toObject();
                m_answers.append({
                    obj["domain"].toString(),
                    obj["facet"].toInt(),
                    obj["score"].toInt()
                });
            }
        }
    }
}

void TestController::resetProgress()
{
    QSettings settings;
    settings.clear();
    m_currentQuestionIndex = 0;
    m_testCompleted = false;
    m_answers.clear();
    emit currentQuestionIndexChanged();
    emit testCompletedChanged();
}

QString TestController::exportAnswers() const
{
    QJsonArray answersArray;
    for (const Answer &ans : m_answers) {
        QJsonObject obj;
        obj["d"] = ans.domain;
        obj["f"] = ans.facet;
        obj["s"] = ans.score;
        answersArray.append(obj);
    }
    
    QJsonObject stateObj;
    stateObj["i"] = m_currentQuestionIndex;
    stateObj["c"] = m_testCompleted;
    stateObj["a"] = answersArray;

    QJsonDocument doc(stateObj);
    return QString::fromUtf8(doc.toJson(QJsonDocument::Compact).toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals));
}

bool TestController::importAnswers(const QString &data)
{
    QByteArray decoded = QByteArray::fromBase64Encoding(data.toUtf8(), QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals).decoded;
    if (decoded.isEmpty()) return false;

    QJsonDocument doc = QJsonDocument::fromJson(decoded);
    if (!doc.isObject()) return false;

    QJsonObject stateObj = doc.object();
    int newIndex = stateObj["i"].toInt();
    bool newCompleted = stateObj["c"].toBool();
    QJsonArray arr = stateObj["a"].toArray();

    QList<Answer> newAnswers;
    for (const QJsonValue &val : arr) {
        QJsonObject obj = val.toObject();
        newAnswers.append({
            obj["d"].toString(),
            obj["f"].toInt(),
            obj["s"].toInt()
        });
    }

    m_currentQuestionIndex = newIndex;
    m_testCompleted = newCompleted;
    m_answers = newAnswers;

    saveProgress();
    
    emit currentQuestionIndexChanged();
    emit testCompletedChanged();
    return true;
}

void TestController::submitAnswer(const QString &domain, int facet, int score)
{
    m_answers.append({domain, facet, score});
    
    // Automatically advance to the next question
    setCurrentQuestionIndex(m_currentQuestionIndex + 1);

    // Assuming 120 questions for this specific test
    if (m_currentQuestionIndex >= 120) {
        m_testCompleted = true;
        emit testCompletedChanged();
    }
    
    saveProgress();
}

QString TestController::determineResultLabel(int score, int count) const
{
    if (count == 0) return "neutral";
    
    double avgScore = static_cast<double>(score) / count;
    if (avgScore > 3.5) {
        return "high";
    } else if (avgScore < 2.5) {
        return "low";
    }
    return "neutral";
}

QVariantMap TestController::calculateResults()
{
    QVariantMap results;

    // First pass: aggregate scores and counts by domain and facet
    struct DomainData {
        int score = 0;
        int count = 0;
        QMap<int, QPair<int, int>> facets; // facet -> <score, count>
    };

    QMap<QString, DomainData> domainMap;

    for (const Answer &answer : m_answers) {
        DomainData &dData = domainMap[answer.domain];
        dData.score += answer.score;
        dData.count++;

        if (answer.facet > 0) {
            dData.facets[answer.facet].first += answer.score;
            dData.facets[answer.facet].second++;
        }
    }

    // Second pass: build the final QVariantMap output structured similarly to the TS results
    for (auto it = domainMap.cbegin(); it != domainMap.cend(); ++it) {
        const QString &domainKey = it.key();
        const DomainData &dData = it.value();

        QVariantMap domainResult;
        domainResult["score"] = dData.score;
        domainResult["count"] = dData.count;
        domainResult["result"] = determineResultLabel(dData.score, dData.count);

        QVariantMap facetResults;
        for (auto fIt = dData.facets.cbegin(); fIt != dData.facets.cend(); ++fIt) {
            int facetKey = fIt.key();
            int fScore = fIt.value().first;
            int fCount = fIt.value().second;

            QVariantMap facetResult;
            facetResult["score"] = fScore;
            facetResult["count"] = fCount;
            facetResult["result"] = determineResultLabel(fScore, fCount);
            
            facetResults[QString::number(facetKey)] = facetResult;
        }

        domainResult["facet"] = facetResults;
        results[domainKey] = domainResult;
    }

    return results;
}
