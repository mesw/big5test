#include "TestController.h"
#include <QVariant>
#include <QDebug>

TestController::TestController(QObject *parent)
    : QObject(parent)
{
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
