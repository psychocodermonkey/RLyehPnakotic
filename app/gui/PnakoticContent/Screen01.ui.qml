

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
    width: Constants.width
    height: Constants.height
    color: "#0b0e0a"

    Rectangle {
        id: headerBar
        x: 16
        y: 12
        width: 1408
        height: 60
        color: "#090c08"
        radius: 12
        border.color: "#45551c"
        border.width: 1

        Text {
            id: windowTitle
            x: 616
            y: 14
            text: qsTr("R'Lyeh Pnakotic")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 27
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    Text {
        id: appMainTitle
        x: 48
        y: 110
        width: 620
        color: "#a8c52e"
        text: qsTr("R'Lyeh Pnakotic")
        font.family: "Metamorphous"
        font.pixelSize: 48

        Text {
            id: appSubTitle
            x: 12
            y: 64
            width: 600
            color: "#a8c52e"
            text: qsTr("VERSION ENCODED. TRUTH RETRIEVABLE.")
            font.family: "Metamorphous"
            font.pixelSize: 18
        }
    }

    Rectangle {
        id: workPanel
        x: 32
        y: 210
        width: 640
        height: 610
        color: "#11150f"
        radius: 18
        border.color: "#596b24"
        border.width: 2

        Button {
            id: decodeTab
            x: 18
            y: -24
            width: 150
            height: 44
            text: qsTr("DECODE")
            background: Rectangle {
                color: "#1c2512"
                radius: 9
                border.color: "#a8c52e"
                border.width: 2
            }
            contentItem: Text {
                text: decodeTab.text
                color: "#c8df61"
                font.family: "Metamorphous"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: encodeTab
            x: 176
            y: -24
            width: 150
            height: 44
            text: qsTr("ENCODE")
            background: Rectangle {
                color: "#10140e"
                radius: 9
                border.color: "#596b24"
                border.width: 1
            }
            contentItem: Text {
                text: encodeTab.text
                color: "#87915f"
                font.family: "Metamorphous"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Text {
            id: projectLabel
            x: 28
            y: 51
            text: qsTr("PROJECT")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 19
        }

        ComboBox {
            id: projectBox
            x: 28
            y: 79
            width: 584
            height: 44
            model: ["R'Lyeh PSX", "R'Lyeh Pnakotic"]
            font.pixelSize: 17
            background: Rectangle {
                color: "#090c08"
                radius: 7
                border.color: "#596b24"
                border.width: 1
            }
        }

        Rectangle {
            id: projectRule
            x: 28
            y: 135
            width: 584
            height: 1
            color: "#3b4822"
        }

        Text {
            id: versionLabel
            x: 28
            y: 150
            text: qsTr("VERSION (X.Y.Z.W)")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 18
        }

        TextField {
            id: versionInput
            x: 28
            y: 179
            width: 382
            height: 46
            color: "#c8df61"
            font.pixelSize: 23
            placeholderText: qsTr("X.Y.Z.W")
            background: Rectangle {
                color: "#090c08"
                radius: 7
                border.color: "#596b24"
                border.width: 1
            }
        }

        Button {
            id: decodeButton
            x: 424
            y: 179
            width: 188
            height: 46
            text: qsTr("DECODE")
            background: Rectangle {
                color: "#1c2512"
                radius: 7
                border.color: "#778b2d"
                border.width: 2
            }
            contentItem: Text {
                text: decodeButton.text
                color: "#c8df61"
                font.family: "Metamorphous"
                font.pixelSize: 18
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Rectangle {
            id: resultRule
            x: 28
            y: 247
            width: 584
            height: 1
            color: "#596b24"
        }

        Text {
            id: resultsTitle
            x: 28
            y: 267
            text: qsTr("DECODED INFORMATION")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 19
        }

        Text {
            id: dateLabel
            x: 28
            y: 308
            text: qsTr("COMMIT DATE")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 15
        }

        TextField {
            id: dateOutput
            x: 28
            y: 331
            width: 584
            height: 41
            readOnly: true
            color: "#c8df61"
            font.pixelSize: 20
            placeholderText: qsTr("YYYY-MM-DD")
            background: Rectangle {
                color: "#090c08"
                radius: 7
                border.color: "#475628"
                border.width: 1
            }
        }

        Text {
            id: prefixLabel
            x: 28
            y: 388
            text: qsTr("COMMIT HASH PREFIX (FIRST 6 HEX)")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 15
        }

        TextField {
            id: prefixOutput
            x: 28
            y: 411
            width: 584
            height: 41
            readOnly: true
            color: "#c8df61"
            font.pixelSize: 20
            placeholderText: qsTr("First six hexadecimal characters")
            background: Rectangle {
                color: "#090c08"
                radius: 7
                border.color: "#475628"
                border.width: 1
            }
        }

        Text {
            id: statusLabel
            x: 28
            y: 468
            text: qsTr("VALIDITY")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 15
        }

        Rectangle {
            id: statusBox
            x: 28
            y: 491
            width: 584
            height: 42
            color: "#090c08"
            radius: 7
            border.color: "#475628"
            border.width: 1

            Text {
                id: statusText
                x: 15
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("AWAITING VERSION")
                color: "#b8a76a"
                font.family: "Metamorphous"
                font.pixelSize: 16
            }
        }

        Button {
            id: pasteButton
            x: 28
            y: 549
            width: 160
            height: 43
            text: qsTr("PASTE")
            background: Rectangle {
                color: "#151a10"
                radius: 8
                border.color: "#6b7335"
                border.width: 1
            }
            contentItem: Text {
                text: pasteButton.text
                color: "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: clearButton
            x: 198
            y: 549
            width: 160
            height: 43
            text: qsTr("CLEAR")
            background: Rectangle {
                color: "#151a10"
                radius: 8
                border.color: "#6b7335"
                border.width: 1
            }
            contentItem: Text {
                text: clearButton.text
                color: "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: swapButton
            x: 368
            y: 549
            width: 244
            height: 43
            text: qsTr("SWAP TO ENCODE")
            background: Rectangle {
                color: "#151a10"
                radius: 8
                border.color: "#6b7335"
                border.width: 1
            }
            contentItem: Text {
                text: swapButton.text
                color: "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 15
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }

    Rectangle {
        id: artPanel
        x: 700
        y: 92
        width: 708
        height: 728
        color: "#0e130b"
        radius: 24
        border.color: "#45541c"
        border.width: 2

        Rectangle {
            id: artHalo
            x: 81
            y: 68
            width: 546
            height: 546
            color: "#111a08"
            radius: 273
            border.color: "#4c611b"
            border.width: 3
        }

        Image {
            id: characterArt
            x: 22
            y: 75
            width: 664
            height: 620
            source: "images/vaulketh-cryptex.png"
            fillMode: Image.PreserveAspectFit
        }

        Button {
            id: helpButton
            x: 640
            y: 18
            width: 45
            height: 42
            text: "?"
            background: Rectangle {
                color: "#10140e"
                radius: 8
                border.color: "#778b2d"
                border.width: 1
            }
            contentItem: Text {
                text: helpButton.text
                color: "#c8df61"
                font.family: "Metamorphous"
                font.pixelSize: 27
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }

    Rectangle {
        id: footerBar
        x: 16
        y: 835
        width: 1408
        height: 53
        color: "#090c08"
        radius: 12
        border.color: "#45551c"
        border.width: 1

        Button {
            id: aboutButton
            x: 25
            y: 9
            width: 150
            height: 35
            text: qsTr("ABOUT")
            background: Rectangle {
                color: "#151a10"
                radius: 7
                border.color: "#6b7335"
                border.width: 1
            }
            contentItem: Text {
                text: aboutButton.text
                color: "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Text {
            id: footerTitle
            x: 490
            y: 3
            width: 428
            text: qsTr("R'Lyeh Pnakotic")
            color: "#b5c667"
            font.family: "Metamorphous"
            font.pixelSize: 20
            horizontalAlignment: Text.AlignHCenter
        }

        Text {
            id: footerTagline
            x: 490
            y: 28
            width: 428
            text: qsTr("THE LOCATOR, NOT THE TIME.")
            color: "#a8c52e"
            font.family: "Metamorphous"
            font.pixelSize: 13
            horizontalAlignment: Text.AlignHCenter
        }

        Button {
            id: specButton
            x: 1132
            y: 9
            width: 250
            height: 35
            text: qsTr("VIEW SPECIFICATION")
            background: Rectangle {
                color: "#151a10"
                radius: 7
                border.color: "#6b7335"
                border.width: 1
            }
            contentItem: Text {
                text: specButton.text
                color: "#a8c52e"
                font.family: "Metamorphous"
                font.pixelSize: 15
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
