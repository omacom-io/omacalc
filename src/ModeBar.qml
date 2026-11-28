import QtQuick

// The row of modes along the top, like the mode menu in desktop calculators
// but always in view. Ctrl+1 to Ctrl+4 switch between them too.
Row {
    id: bar

    property int current: 0
    property var labels: []
    property color pageColor: "#101010"
    property color inkColor: "#eeeeee"
    property color accentColor: "#5584aa"
    property int fontPixelSize: 14

    signal selected(int index)

    spacing: 4

    function mixColors(base, tint, amount) {
        return Qt.rgba(
            base.r + (tint.r - base.r) * amount,
            base.g + (tint.g - base.g) * amount,
            base.b + (tint.b - base.b) * amount, 1);
    }

    Repeater {
        model: bar.labels

        Rectangle {
            readonly property bool active: index === bar.current
            width: label.implicitWidth + bar.fontPixelSize * 1.4
            height: Math.round(bar.fontPixelSize * 2.1)
            radius: Math.min(8, height * 0.25)
            color: active ? bar.mixColors(bar.pageColor, bar.inkColor, 0.12)
                          : (hit.containsMouse ? bar.mixColors(bar.pageColor, bar.inkColor, 0.06)
                                               : "transparent")

            Accessible.role: Accessible.PageTab
            Accessible.name: modelData
            Accessible.onPressAction: bar.selected(index)

            Text {
                id: label
                anchors.centerIn: parent
                text: modelData
                color: parent.active ? bar.inkColor : bar.mixColors(bar.pageColor, bar.inkColor, 0.55)
                font.family: "iA Writer Mono S"
                font.pixelSize: bar.fontPixelSize
                font.bold: parent.active
            }

            Rectangle {
                visible: parent.active
                anchors.bottom: parent.bottom
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.5
                height: 2
                color: bar.accentColor
            }

            MouseArea {
                id: hit
                anchors.fill: parent
                hoverEnabled: true
                onClicked: bar.selected(index)
            }
        }
    }
}
