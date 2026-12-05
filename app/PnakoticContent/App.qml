import QtQuick
import Pnakotic

Window {
    id: preview
    property var controller: null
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
    }

}
