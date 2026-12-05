import QtQuick
import Pnakotic

Window {
    id: preview
    property var controller: null

    function resetDecodeResult() {
        mainScreen.dateOutput.text = ""
        mainScreen.prefixOutput.text = ""
        mainScreen.statusText.text = qsTr("AWAITING VERSION")
        mainScreen.statusText.color = "#b8a76a"
    }

    function decodeVersion() {
        if (!controller)
            return

        const result = controller.decode(mainScreen.projectBox.currentIndex, mainScreen.versionInput.text)
        mainScreen.dateOutput.text = result.valid ? result.commitDate : ""
        mainScreen.prefixOutput.text = result.valid ? result.commitPrefix : ""
        mainScreen.statusText.text = result.status
        mainScreen.statusText.color = result.valid ? "#c8df61" : "#d88973"
    }

    width: mainScreen.width
    height: mainScreen.height
    minimumWidth: 900
    minimumHeight: 563
    color: "#0b0e0a"
    visible: true
    title: "Pnakotic"

    Screen01 {
        id: mainScreen
        anchors.centerIn: parent
        scale: Math.min(preview.width / width, preview.height / height)

        projectBox.onCurrentIndexChanged: preview.resetDecodeResult()
        versionInput.onAccepted: preview.decodeVersion()
        decodeButton.onClicked: preview.decodeVersion()
        clearButton.onClicked: {
            mainScreen.versionInput.text = ""
            preview.resetDecodeResult()
        }
    }

    Component.onCompleted: {
        if (controller)
            mainScreen.projectBox.model = controller.projects
    }
}
