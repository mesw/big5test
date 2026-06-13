#pragma once
#include <QObject>
#include <QVariantMap>
#include <QList>

struct Answer {
    QString domain;
    int facet;
    int score;
};

class TestController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int currentQuestionIndex READ currentQuestionIndex WRITE setCurrentQuestionIndex NOTIFY currentQuestionIndexChanged)
    Q_PROPERTY(bool testCompleted READ testCompleted NOTIFY testCompletedChanged)

public:
    explicit TestController(QObject *parent = nullptr);

    int currentQuestionIndex() const;
    void setCurrentQuestionIndex(int index);

    bool testCompleted() const;

    Q_INVOKABLE void submitAnswer(const QString &domain, int facet, int score);
    Q_INVOKABLE QVariantMap calculateResults();

    Q_INVOKABLE void resetProgress();
    Q_INVOKABLE QString exportAnswers() const;
    Q_INVOKABLE bool importAnswers(const QString &data);

signals:
    void currentQuestionIndexChanged();
    void testCompletedChanged();

private:
    QString determineResultLabel(int score, int count) const;
    void saveProgress();
    void loadProgress();

    int m_currentQuestionIndex = 0;
    bool m_testCompleted = false;
    QList<Answer> m_answers;
};
