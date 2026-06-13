import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Controls.Material
import Big5App

ApplicationWindow {
    id: mainWindow
    width: 900
    height: 700
    visible: true
    title: qsTr("Big5 Personality Test")

    property bool isDarkMode: true
    Material.theme: isDarkMode ? Material.Dark : Material.Light
    Material.accent: Material.DeepPurple

    property color cardBgColor: isDarkMode ? "#1e1e1e" : "#f5f5f5"
    property color cardBorderColor: isDarkMode ? "#333333" : "#dddddd"
    property color successColor: isDarkMode ? "#81c784" : "green"
    property color errorColor: isDarkMode ? "#e57373" : "red"
    property color neutralColor: isDarkMode ? "#aaaaaa" : "gray"
    property color dividerColor: isDarkMode ? "#333333" : "#eeeeee"

    RowLayout {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 15
        z: 10

        ComboBox {
            id: languageSelector
            Layout.preferredWidth: 180
            font.pixelSize: 13
            model: availableLanguages
            textRole: "name"
            valueRole: "code"
            
            onActivated: {
                currentLanguageCode = currentValue
            }
            
            Component.onCompleted: {
                // Find English index by default
                for (var i = 0; i < count; i++) {
                    if (model[i].code === "en") {
                        currentIndex = i
                        currentLanguageCode = "en"
                        questionModel.loadQuestions("en")
                        currentChoices = questionModel.getChoices("en")
                        break
                    }
                }
            }
        }
    }

    RowLayout {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 15
        spacing: 15
        z: 10

        Label {
            text: "Dark Mode"
            font.pixelSize: 13
            Layout.alignment: Qt.AlignVCenter
        }
        Switch {
            checked: isDarkMode
            onCheckedChanged: isDarkMode = checked
        }
    }

    property var availableLanguages: questionModel.getAvailableLanguages()
    property string currentLanguageCode: "en"
    property var currentChoices: ["1", "2", "3", "4", "5"]

    onCurrentLanguageCodeChanged: {
        questionModel.loadQuestions(currentLanguageCode)
        currentChoices = questionModel.getChoices(currentLanguageCode)
        if (stackLayout.currentIndex === 2) {
            generateFinalResults()
        }
    }

    QuestionModel {
        id: questionModel
    }

    TestController {
        id: testController
        onTestCompletedChanged: {
            if (testCompleted) {
                generateFinalResults();
                stackLayout.currentIndex = 2; // Switch to results view
            }
        }
    }

    property var finalResultsData: []

    function generateFinalResults() {
        var rawScores = testController.calculateResults();
        var templates = questionModel.getResultsTemplate(currentLanguageCode);
        var merged = [];

        for (var i = 0; i < templates.length; i++) {
            var tpl = templates[i];
            var key = tpl.domain;
            var scoreData = rawScores[key];
            
            if (!scoreData) continue;

            // Find matching result text (high, low, neutral)
            var resText = "";
            for (var j = 0; j < tpl.results.length; j++) {
                if (tpl.results[j].score === scoreData.result) {
                    resText = tpl.results[j].text;
                    break;
                }
            }

            // Map facets
            var mergedFacets = [];
            for (var f = 0; f < tpl.facets.length; f++) {
                var fTpl = tpl.facets[f];
                var fScoreData = scoreData.facet[fTpl.facet.toString()];
                if (fScoreData) {
                    mergedFacets.push({
                        title: fTpl.title,
                        score: fScoreData.score,
                        resultLabel: fScoreData.result
                    });
                }
            }

            merged.push({
                domain: tpl.domain,
                title: tpl.title,
                score: scoreData.score,
                resultLabel: scoreData.result,
                resultText: resText,
                facets: mergedFacets
            });
        }
        finalResultsData = merged;
    }

    StackLayout {
        id: stackLayout
        anchors.fill: parent
        currentIndex: 0

        // View 0: Intro
        Item {
            ColumnLayout {
                anchors.centerIn: parent
                spacing: 30

                Label {
                    text: "Big Five Personality Test"
                    font.pixelSize: 32
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                }

                Label {
                    text: "Discover your personality traits across five major domains: \nOpenness, Conscientiousness, Extraversion, Agreeableness, and Neuroticism."
                    font.pixelSize: 16
                    horizontalAlignment: Text.AlignHCenter
                    Layout.alignment: Qt.AlignHCenter
                }

                Button {
                    text: "Start Test"
                    font.pixelSize: 18
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: 200
                    Layout.preferredHeight: 50
                    onClicked: stackLayout.currentIndex = 1
                }
            }
        }

        // View 1: Question Flow
        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 40
                spacing: 30

                Label {
                    text: "Question " + (testController.currentQuestionIndex + 1) + " of " + questionModel.count
                    font.pixelSize: 18
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 150
                    color: cardBgColor
                    radius: 10
                    border.color: cardBorderColor

                    property var currentQuestion: (currentLanguageCode && testController.currentQuestionIndex < questionModel.count) ? questionModel.getQuestion(testController.currentQuestionIndex) : null

                    Label {
                        id: questionText
                        anchors.centerIn: parent
                        text: parent.currentQuestion && parent.currentQuestion.text ? parent.currentQuestion.text : ""
                        font.pixelSize: 24
                        wrapMode: Text.WordWrap
                        horizontalAlignment: Text.AlignHCenter
                        width: parent.width - 40
                    }
                }

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 15

                    Button { text: currentChoices[0] || "1"; onClicked: submit(1) }
                    Button { text: currentChoices[1] || "2"; onClicked: submit(2) }
                    Button { text: currentChoices[2] || "3"; onClicked: submit(3) }
                    Button { text: currentChoices[3] || "4"; onClicked: submit(4) }
                    Button { text: currentChoices[4] || "5"; onClicked: submit(5) }
                }
                
                Item { Layout.fillHeight: true } // Spacer
            }
        }

        // View 2: Results
        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                
                Label {
                    text: "Your Personality Profile"
                    font.pixelSize: 28
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                }

                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 20
                    model: finalResultsData

                    delegate: Rectangle {
                        width: ListView.view.width
                        height: childrenRect.height + 30
                        color: cardBgColor
                        border.color: cardBorderColor
                        radius: 8

                        ColumnLayout {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: parent.top
                            anchors.margins: 15
                            spacing: 10

                            RowLayout {
                                Layout.fillWidth: true
                                Label {
                                    text: modelData.title
                                    font.pixelSize: 22
                                    font.bold: true
                                    Layout.fillWidth: true
                                }
                                Label {
                                    text: "Score: " + modelData.score + " (" + modelData.resultLabel.toUpperCase() + ")"
                                    font.pixelSize: 18
                                    font.bold: true
                                    color: modelData.resultLabel === "high" ? successColor : (modelData.resultLabel === "low" ? errorColor : neutralColor)
                                }
                            }

                            Label {
                                text: modelData.resultText
                                font.pixelSize: 16
                                wrapMode: Text.WordWrap
                                Layout.fillWidth: true
                            }

                            Rectangle {
                                Layout.fillWidth: true
                                height: 1
                                color: dividerColor
                            }

                            Label {
                                text: "Facets breakdown:"
                                font.pixelSize: 16
                                font.bold: true
                                Layout.topMargin: 10
                            }

                            Repeater {
                                model: modelData.facets
                                delegate: RowLayout {
                                    Layout.fillWidth: true
                                    Label {
                                        text: "• " + modelData.title
                                        font.pixelSize: 14
                                        Layout.fillWidth: true
                                    }
                                    Label {
                                        text: modelData.score + " (" + modelData.resultLabel + ")"
                                        font.pixelSize: 14
                                        color: neutralColor
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    function submit(rawScore) {
        if (testController.currentQuestionIndex >= questionModel.count) return;
        
        var q = questionModel.getQuestion(testController.currentQuestionIndex);
        if (!q) return;
        
        var domain = q.domain;
        var facet = q.facet;
        var keyed = q.keyed;
        
        var finalScore = (keyed === "minus") ? (6 - rawScore) : rawScore;
        testController.submitAnswer(domain, facet, finalScore);
    }
}
