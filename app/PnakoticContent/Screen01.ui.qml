

/*
This is a UI file (.ui.qml) that is intended to be edited in Qt Design Studio only.
It is supposed to be strictly declarative and only uses a subset of QML. If you edit
this file manually, you might introduce QML code that is not supported by Qt Design Studio.
Check out https://doc.qt.io/qtcreator/creator-quick-ui-forms.html for details on .ui.qml files.
*/
import QtQuick
import QtQuick.Controls
import Pnakotic

Rectangle {
    id: formMain
    property alias projectBox: projectBox
    property alias versionInput: versionInput
    property alias decodeButton: decodeButton
    property alias dateOutput: dateOutput
    property alias prefixOutput: prefixOutput
    property alias statusText: statusText
    property alias clearButton: clearButton
    width: Constants.width
    height: Constants.height
    color: "#0b0e0a"

    Rectangle {
        id: headerBar
        x: 12
        y: 9
        width: 1056
        height: 45
        color: "#090c08"
        radius: 9
        border.color: "#45551c"
        border.width: 0.75

        Text {
            id: windowTitle
            x: 462
            y: 10.5
            text: qsTr("R'Lyeh Pnakotic")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 20
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    Text {
        id: appMainTitle
        x: 39
        y: 69
        width: 465
        color: "#a8c52e"
        text: qsTr("R'Lyeh Pnakotic")
        font.family: "Metamorphous"
        font.pixelSize: 36

        Text {
            id: appSubTitle
            x: 9
            y: 48
            width: 450
            color: "#a8c52e"
            text: qsTr("VERSION ENCODED. TRUTH RETRIEVABLE.")
            font.family: "Metamorphous"
            font.pixelSize: 14
        }
    }

    Rectangle {
        id: workPanel
        x: 24
        y: 157.5
        width: 480
        height: 457.5
        color: "#11150f"
        radius: 13.5
        border.color: "#596b24"
        border.width: 1.5

        Button {
            id: decodeTab
            x: 14
            y: -18
            width: 113
            height: 40
            text: qsTr("DECODE")
            background: Rectangle {
                color: decodeTab.down ? "#c8df61" : "#1c2512"
                radius: 6.75
                border.color: "#a8c52e"
                border.width: 1.5
            }
            contentItem: Text {
                text: decodeTab.text
                color: decodeTab.down ? "#1c2512" : "#c8df61"
                font.family: "Metamorphous"
                font.pixelSize: 15
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: encodeTab
            x: 132
            y: -18
            width: 113
            height: 40
            text: qsTr("ENCODE")
            background: Rectangle {
                color: encodeTab.down ? "#87915f" : "#10140e"
                radius: 6.75
                border.color: "#596b24"
                border.width: 0.75
            }
            contentItem: Text {
                text: encodeTab.text
                color: encodeTab.down ? "#10140e" : "#87915f"
                font.family: "Metamorphous"
                font.pixelSize: 15
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Text {
            id: projectLabel
            x: 21
            y: 38.25
            text: qsTr("PROJECT")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 14
        }

        ComboBox {
            id: projectBox
            x: 21
            y: 59.25
            width: 438
            height: 33
            model: ["R'Lyeh PSX", "R'Lyeh Pnakotic"]
            font.pixelSize: 13
            background: Rectangle {
                color: "#090c08"
                radius: 5.25
                border.color: "#596b24"
                border.width: 0.75
            }
        }

        Rectangle {
            id: projectRule
            x: 21
            y: 101.25
            width: 438
            height: 0.75
            color: "#3b4822"
        }

        Text {
            id: versionLabel
            x: 21
            y: 112.5
            text: qsTr("VERSION (X.Y.Z.W)")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 14
        }

        TextField {
            id: versionInput
            x: 21
            y: 134.25
            width: 286.5
            height: 34.5
            color: "#c8df61"
            font.pixelSize: 17
            placeholderText: versionInput.text.length === 0 ? qsTr("X.Y.Z.W") : ""
            background: Rectangle {
                color: "#090c08"
                radius: 5.25
                border.color: "#596b24"
                border.width: 0.75
            }
        }

        Button {
            id: decodeButton
            x: 318
            y: 132
            width: 141
            height: 40
            text: qsTr("DECODE")
            background: Rectangle {
                color: decodeButton.down ? "#c8df61" : "#1c2512"
                radius: 5.25
                border.color: "#778b2d"
                border.width: 1.5
            }
            contentItem: Text {
                text: decodeButton.text
                color: decodeButton.down ? "#1c2512" : "#c8df61"
                font.family: "Metamorphous"
                font.pixelSize: 14
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Rectangle {
            id: resultRule
            x: 21
            y: 185.25
            width: 438
            height: 0.75
            color: "#596b24"
        }

        Text {
            id: resultsTitle
            x: 21
            y: 200.25
            text: qsTr("DECODED INFORMATION")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 14
        }

        Text {
            id: dateLabel
            x: 21
            y: 231
            text: qsTr("COMMIT DATE")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 11
        }

        TextField {
            id: dateOutput
            x: 21
            y: 248.25
            width: 438
            height: 30.75
            readOnly: true
            color: "#c8df61"
            font.pixelSize: 15
            placeholderText: dateOutput.text.length === 0 ? qsTr("YYYY-MM-DD") : ""
            background: Rectangle {
                color: "#090c08"
                radius: 5.25
                border.color: "#475628"
                border.width: 0.75
            }
        }

        Text {
            id: prefixLabel
            x: 21
            y: 291
            text: qsTr("COMMIT HASH PREFIX (FIRST 6 HEX)")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 11
        }

        TextField {
            id: prefixOutput
            x: 21
            y: 308.25
            width: 438
            height: 30.75
            readOnly: true
            color: "#c8df61"
            font.pixelSize: 15
            placeholderText: prefixOutput.text.length === 0 ? qsTr("First six hexadecimal characters") : ""
            background: Rectangle {
                color: "#090c08"
                radius: 5.25
                border.color: "#475628"
                border.width: 0.75
            }
        }

        Text {
            id: statusLabel
            x: 21
            y: 351
            text: qsTr("VALIDITY")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 11
        }

        Rectangle {
            id: statusBox
            x: 21
            y: 368.25
            width: 438
            height: 31.5
            color: "#090c08"
            radius: 5.25
            border.color: "#475628"
            border.width: 0.75

            Text {
                id: statusText
                x: 11.25
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("AWAITING VERSION")
                color: "#b8a76a"
                font.family: "Metamorphous"
                font.pixelSize: 12
            }
        }

        Button {
            id: pasteButton
            x: 21
            y: 410
            width: 120
            height: 32
            text: qsTr("PASTE")
            background: Rectangle {
                color: pasteButton.down ? "#a8c52e" : "#151a10"
                radius: 6
                border.color: "#6b7335"
                border.width: 0.75
            }
            contentItem: Text {
                text: pasteButton.text
                color: pasteButton.down ? "#151a10" : "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 12
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: clearButton
            x: 149
            y: 410
            width: 120
            height: 34
            text: qsTr("CLEAR")
            background: Rectangle {
                color: clearButton.down ? "#a8c52e" : "#151a10"
                radius: 6
                border.color: "#6b7335"
                border.width: 0.75
            }
            contentItem: Text {
                text: clearButton.text
                color: clearButton.down ? "#151a10" : "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 12
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: swapButton
            x: 276
            y: 410
            width: 183
            height: 34
            text: qsTr("SWAP TO ENCODE")
            background: Rectangle {
                color: swapButton.down ? "#a8c52e" : "#151a10"
                radius: 6
                border.color: "#6b7335"
                border.width: 0.75
            }
            contentItem: Text {
                text: swapButton.text
                color: swapButton.down ? "#151a10" : "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 11
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }

    Rectangle {
        id: artPanel
        x: 525
        y: 69
        width: 531
        height: 546
        color: "#0e130b"
        radius: 18
        border.color: "#45541c"
        border.width: 1.5

        Rectangle {
            id: artHalo
            x: 60.75
            y: 51
            width: 409.5
            height: 409.5
            color: "#111a08"
            radius: 204.75
            border.color: "#4c611b"
            border.width: 2.25
        }

        Image {
            id: characterArt
            x: 16.5
            y: 56.25
            width: 498
            height: 465
            source: "images/vaulketh-cryptex.png"
            fillMode: Image.PreserveAspectFit
        }

        Button {
            id: helpButton
            x: 480
            y: 13.5
            width: 33.75
            height: 45
            text: "?"
            bottomPadding: 16
            topPadding: 16
            rightPadding: 16
            leftPadding: 16
            font.pointSize: 12
            background: Rectangle {
                color: helpButton.down ? "#c8df61" : "#10140e"
                radius: 6
                border.color: "#778b2d"
                border.width: 0.75
            }
            contentItem: Text {
                text: helpButton.text
                color: helpButton.down ? "#10140e" : "#c8df61"
                font.family: "Metamorphous"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }

    Rectangle {
        id: footerBar
        x: 12
        y: 626.25
        width: 1056
        height: 39.75
        color: "#090c08"
        radius: 9
        border.color: "#45551c"
        border.width: 0.75

        Button {
            id: aboutButton
            x: 19
            y: 3
            width: 113
            height: 35
            text: qsTr("ABOUT")
            background: Rectangle {
                color: aboutButton.down ? "#a8c52e" : "#151a10"
                radius: 5.25
                border.color: "#6b7335"
                border.width: 0.75
            }
            contentItem: Text {
                text: aboutButton.text
                color: aboutButton.down ? "#151a10" : "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 12
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Text {
            id: footerTitle
            x: 367.5
            y: 2.25
            width: 321
            text: qsTr("R'Lyeh Pnakotic")
            color: "#b5c667"
            font.family: "Metamorphous"
            font.pixelSize: 15
            horizontalAlignment: Text.AlignHCenter
        }

        Text {
            id: footerTagline
            x: 367.5
            y: 21
            width: 321
            text: qsTr("THE LOCATOR, NOT THE TIME.")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 10
            horizontalAlignment: Text.AlignHCenter
        }

        Button {
            id: specButton
            x: 849
            y: 3
            width: 187.5
            height: 35
            text: qsTr("VIEW SPECIFICATION")
            background: Rectangle {
                color: specButton.down ? "#a8c52e" : "#151a10"
                radius: 5.25
                border.color: "#6b7335"
                border.width: 0.75
            }
            contentItem: Text {
                text: specButton.text
                color: specButton.down ? "#151a10" : "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 11
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
