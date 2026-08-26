#pragma once
#include <QObject>
#include <QVariantMap>
#include <QList>

class QuestionModel;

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
    Q_PROPERTY(QuestionModel* questionModel READ questionModel WRITE setQuestionModel NOTIFY questionModelChanged)

public:
    explicit TestController(QObject *parent = nullptr);

    int currentQuestionIndex() const;
    void setCurrentQuestionIndex(int index);

    bool testCompleted() const;

    QuestionModel* questionModel() const;
    void setQuestionModel(QuestionModel *model);

    Q_INVOKABLE void submitAnswer(const QString &domain, int facet, int score);
    Q_INVOKABLE QVariantMap calculateResults();

    Q_INVOKABLE void resetProgress();
    Q_INVOKABLE QString exportAnswers() const;
    Q_INVOKABLE bool importAnswers(const QString &data);
    Q_INVOKABLE void copyToClipboard(const QString &text);
    Q_INVOKABLE QString pasteFromClipboard() const;

signals:
    void currentQuestionIndexChanged();
    void testCompletedChanged();
    void questionModelChanged();

private:
    QString determineResultLabel(int score, int count) const;
    void saveProgress();
    void loadProgress();

    int m_currentQuestionIndex = 0;
    bool m_testCompleted = false;
    QList<Answer> m_answers;
    QuestionModel* m_questionModel = nullptr;
};
