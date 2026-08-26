#include "TestController.h"
#include "QuestionModel.h"
#include <QVariant>
#include <QDebug>
#include <QSettings>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>
#include <QGuiApplication>
#include <QClipboard>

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

QuestionModel* TestController::questionModel() const
{
    return m_questionModel;
}

void TestController::setQuestionModel(QuestionModel *model)
{
    if (m_questionModel != model) {
        m_questionModel = model;
        emit questionModelChanged();
    }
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
            m_answers.reserve(arr.size());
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
    QStringList scores;
    scores.reserve(m_answers.size());
    for (const Answer &ans : m_answers) {
        scores.append(QString::number(ans.score));
    }
    
    return QString("%1;%2;%3")
        .arg(m_currentQuestionIndex)
        .arg(m_testCompleted ? 1 : 0)
        .arg(scores.join(""));
}

bool TestController::importAnswers(const QString &data)
{
    if (!m_questionModel) {
        qWarning() << "Cannot import answers: QuestionModel is not set.";
        return false;
    }

    QStringList parts = data.split(';');
    if (parts.size() != 3) return false;

    bool ok_index, ok_completed;
    int newIndex = parts[0].toInt(&ok_index);
    int completedFlag = parts[1].toInt(&ok_completed);

    if (!ok_index || !ok_completed) return false;

    QString scoresStr = parts[2];
    if (scoresStr.length() != newIndex) return false; // Basic validation

    QList<Answer> newAnswers;
    newAnswers.reserve(newIndex);
    for (int i = 0; i < newIndex; ++i) {
        QVariantMap q = m_questionModel->getQuestion(i);
        if (q.isEmpty()) {
            qWarning() << "Could not get question" << i << "for import.";
            return false;
        }

        int score = QString(scoresStr.at(i)).toInt();

        newAnswers.append({
            q["domain"].toString(),
            q["facet"].toInt(),
            score
        });
    }

    m_currentQuestionIndex = newIndex;
    m_testCompleted = (completedFlag == 1);
    m_answers = newAnswers;

    saveProgress();
    
    emit currentQuestionIndexChanged();
    emit testCompletedChanged();
    return true;
}

void TestController::submitAnswer(const QString &domain, int facet, int score)
{
    m_answers.append({domain, facet, score});
    
    setCurrentQuestionIndex(m_currentQuestionIndex + 1);

    if (m_questionModel && m_currentQuestionIndex >= m_questionModel->rowCount()) {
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

void TestController::copyToClipboard(const QString &text)
{
    QGuiApplication::clipboard()->setText(text);
}

QString TestController::pasteFromClipboard() const
{
    return QGuiApplication::clipboard()->text();
}

QVariantMap TestController::calculateResults()
{
    QVariantMap results;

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
