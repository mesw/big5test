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

    property var availableLanguages: questionModel.getAvailableLanguages()
    property string currentLanguageCode: "en"
    property var currentChoices: ["1", "2", "3", "4", "5"]
    property var uiTranslations: ({})

    onCurrentLanguageCodeChanged: {
        questionModel.loadQuestions(currentLanguageCode)
        currentChoices = questionModel.getChoices(currentLanguageCode)
        uiTranslations = questionModel.getUiTranslations(currentLanguageCode)
        if (stackLayout.currentIndex === 2) {
            generateFinalResults()
        }
    }

    onAvailableLanguagesChanged: {
        uiTranslations = questionModel.getUiTranslations(currentLanguageCode)
    }

    Dialog {
        id: aboutDialog
        x: Math.round((mainWindow.width - width) / 2)
        y: Math.round((mainWindow.height - height) / 2)
        title: "About Big Five Personality Test"
        modal: true
        standardButtons: Dialog.Ok

        ColumnLayout {
            spacing: 15

            Label {
                text: "<b>License:</b> GPL v3<br/>This software is free and open source."
                font.pixelSize: 14
            }
            
            Label {
                text: "Based on data and scoring logic from:<br/><a href='https://github.com/rubynor/bigfive-web'>rubynor/bigfive-web</a>"
                font.pixelSize: 14
                onLinkActivated: function(link) { Qt.openUrlExternally(link) }
            }

            Label {
                text: "Built with the <a href='https://www.qt.io/'>Qt Framework</a>"
                font.pixelSize: 14
                onLinkActivated: function(link) { Qt.openUrlExternally(link) }
            }
        }
    }

    Dialog {
        id: exportDialog
        x: Math.round((mainWindow.width - width) / 2)
        y: Math.round((mainWindow.height - height) / 2)
        width: Math.min(600, mainWindow.width - 40)
        title: "Export Answers"
        modal: true
        
        footer: RowLayout {
            Layout.alignment: Qt.AlignRight
            spacing: 10
            
            Button {
                id: copyButton
                text: "Copy"
                onClicked: {
                    testController.copyToClipboard(exportTextLabel.text)
                    copyButton.text = "Copied!"
                    var timer = Qt.createQmlObject("import QtQuick; Timer {}", copyButton);
                    timer.interval = 1500;
                    timer.repeat = false;
                    timer.triggered.connect(function() {
                        copyButton.text = "Copy";
                        timer.destroy();
                    });
                    timer.start();
                }
            }
            Button {
                text: "Close"
                onClicked: exportDialog.close()
            }
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 15

            Label {
                text: "Copy this code to save your progress:"
                font.pixelSize: 14
            }

            ScrollView {
                Layout.fillWidth: true
                Layout.preferredHeight: 80
                clip: true

                Text {
                    id: exportTextLabel
                    width: parent.width
                    text: ""
                    wrapMode: Text.WrapAnywhere
                    font.family: "monospace"
                    font.pixelSize: 13

                //selectByMouse: true
                }
            }
        }
    }

    Dialog {
        id: importDialog
        x: Math.round((mainWindow.width - width) / 2)
        y: Math.round((mainWindow.height - height) / 2)
        width: Math.min(600, mainWindow.width - 40)
        title: "Import Answers"
        modal: true

        footer: DialogButtonBox {
            Button {
                text: "Paste"
                DialogButtonBox.buttonRole: DialogButtonBox.ActionRole
                onClicked: {
                    importTextArea.text = testController.pasteFromClipboard()
                }
            }
            Button {
                text: "Import"
                DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
            }
            Button {
                text: "Cancel"
                DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
            }
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 15

            Label {
                text: "Paste your code to resume your test:"
                font.pixelSize: 14
            }

            TextArea {
                id: importTextArea
                Layout.fillWidth: true
                wrapMode: Text.WrapAnywhere
                font.family: "monospace"
            }
        }

        onAccepted: {
            if (importTextArea.text.trim() !== "") {
                var success = testController.importAnswers(importTextArea.text.trim());
                if (success) {
                    if (testController.testCompleted) {
                        stackLayout.currentIndex = 2; // Jump to results if completed
                    } else {
                        stackLayout.currentIndex = 1; // Jump to questions
                    }
                }
                importTextArea.text = "";
            }
        }
    }

    // --- Global Header ---
    Item {
        id: globalHeader
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 60
        z: 10

        ComboBox {
            id: languageSelector
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 15
            width: 100
            font.pixelSize: 13
            model: availableLanguages
            textRole: "name"
            valueRole: "code"
            displayText: currentValue ? currentValue.toUpperCase() : ""
            
            onActivated: {
                currentLanguageCode = currentValue
            }
            
            Component.onCompleted: {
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

        RowLayout {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.rightMargin: 15
            spacing: 10

            Button {
                text: "ℹ Info"
                flat: true
                onClicked: aboutDialog.open()
            }

            Label {
                text: "Dark Mode"
                font.pixelSize: 13
            }
            Switch {
                checked: isDarkMode
                onCheckedChanged: isDarkMode = checked
            }
        }
    }

    QuestionModel {
        id: questionModel
    }

    TestController {
        id: testController
        questionModel: questionModel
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

            var resText = "";
            for (var j = 0; j < tpl.results.length; j++) {
                if (tpl.results[j].score === scoreData.result) {
                    resText = tpl.results[j].text;
                    break;
                }
            }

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
                facets: mergedFacets,
                translatedBy: tpl.translated_by || ""
            });
        }
        finalResultsData = merged;
    }

    StackLayout {
        id: stackLayout
        anchors.top: globalHeader.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        currentIndex: 0

        // View 0: Intro
        Item {
            ColumnLayout {
                anchors.centerIn: parent
                width: Math.min(parent.width - 40, 600)
                spacing: 30

                Label {
                    text: uiTranslations.title || "Big Five Personality Test"
                    font.pixelSize: 32
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }

                Label {
                    text: uiTranslations.description || ""
                    font.pixelSize: 16
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                    Layout.alignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                }

                Label {
                    text: uiTranslations.translated_by || ""
                    font.pixelSize: 11
                    font.italic: true
                    color: neutralColor
                    visible: !!uiTranslations.translated_by && currentLanguageCode !== "en"
                    Layout.alignment: Qt.AlignHCenter
                }

                Label {
                    text: "<b>Privacy Note:</b> Your answers are calculated entirely on your device and are never transmitted to any server. No personal data is stored.<br><a href='https://github.com/mesw/big5test'>View the Source Code on GitHub</a>"
                    font.pixelSize: 13
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                    Layout.alignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                    Layout.topMargin: 20
                    Layout.bottomMargin: 10
                    onLinkActivated: function(link) { Qt.openUrlExternally(link) }
                }

                Button {
                    text: testController.currentQuestionIndex > 0 ? (uiTranslations.resume_button || "Resume Test") : (uiTranslations.start_button || "Start Test")
                    font.pixelSize: 18
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: 200
                    Layout.preferredHeight: 50
                    onClicked: {
                        if (testController.testCompleted) {
                            stackLayout.currentIndex = 2
                        } else {
                            stackLayout.currentIndex = 1
                        }
                    }
                }

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 15
                    visible: testController.currentQuestionIndex > 0

                    Button {
                        text: "Reset Progress"
                        flat: true
                        onClicked: {
                            testController.resetProgress()
                            stackLayout.currentIndex = 0
                        }
                    }
                    Button {
                        text: "Export"
                        flat: true
                        onClicked: {
                            exportTextLabel.text = testController.exportAnswers()
                            exportDialog.open()
                        }
                    }
                }

                Button {
                    text: "Import"
                    flat: true
                    visible: testController.currentQuestionIndex === 0
                    Layout.alignment: Qt.AlignHCenter
                    onClicked: importDialog.open()
                }
            }
        }

        // View 1: Question Flow
        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 30

                Label {
                    text: "Question " + (testController.currentQuestionIndex + 1) + " of " + questionModel.count
                    font.pixelSize: 18
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: childrenRect.height + 60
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

                // Response Buttons using Flow for responsive wrapping
                Flow {
                    Layout.fillWidth: true
                    spacing: 10

                    Button { 
                        text: currentChoices[0] || "1"; 
                        onClicked: submit(1); 
                        width: Math.max(160, (parent.width - 40) / 5) 
                    }
                    Button { 
                        text: currentChoices[1] || "2"; 
                        onClicked: submit(2); 
                        width: Math.max(160, (parent.width - 40) / 5) 
                    }
                    Button { 
                        text: currentChoices[2] || "3"; 
                        onClicked: submit(3); 
                        width: Math.max(160, (parent.width - 40) / 5) 
                    }
                    Button { 
                        text: currentChoices[3] || "4"; 
                        onClicked: submit(4); 
                        width: Math.max(160, (parent.width - 40) / 5) 
                    }
                    Button { 
                        text: currentChoices[4] || "5"; 
                        onClicked: submit(5); 
                        width: Math.max(160, (parent.width - 40) / 5) 
                    }
                }

                Button {
                    text: "Cheat (Auto-fill randomly)"
                    font.pixelSize: 14
                    Layout.alignment: Qt.AlignHCenter
                    onClicked: cheat()
                }
                
                Item { Layout.fillHeight: true } // Spacer
            }
        }

        // View 2: Results
        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 20
                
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
                                    wrapMode: Text.WordWrap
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

                            Label {
                                text: modelData.translatedBy
                                font.pixelSize: 10
                                font.italic: true
                                color: neutralColor
                                visible: !!modelData.translatedBy
                                Layout.alignment: Qt.AlignRight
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
                                        wrapMode: Text.WordWrap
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

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 20

                    Button {
                        text: "Export Answers"
                        onClicked: {
                            exportTextLabel.text = testController.exportAnswers()
                            exportDialog.open()
                        }
                    }

                    Button {
                        text: "Retake Test"
                        onClicked: {
                            testController.resetProgress()
                            stackLayout.currentIndex = 0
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

    function cheat() {
        while (testController.currentQuestionIndex < questionModel.count) {
            var randomRawScore = Math.floor(Math.random() * 5) + 1; // 1 to 5
            submit(randomRawScore);
        }
    }
}
