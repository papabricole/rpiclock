import QtQuick 2.11
import QtQuick.Window 2.11
import HomeAssistant 1.0  // Use the name you registered in C++

Window {
    visible: true
    width: 480
    height: 320
    color: "black"
    title: "RpiClock"
    objectName: "window"

    // 1. Data properties (Keep these as they are used for the display)
    property string interior_temperature: "--"
    property string interior_humidity: "--"
    property string exterior_temperature: "--"

    // 2. Subscription objects
    // In HAClient, subscribe() returns an object with a 'value' property
    readonly property var subIntTemp: HAClient.subscribe("sensor.atc_f246_temperature")
    readonly property var subIntHum:  HAClient.subscribe("sensor.atc_f246_humidity")
    readonly property var subExtTemp: HAClient.subscribe("sensor.atc_2d90_temperature")

    Component.onCompleted: {
        HAClient.setConfig("http://motodashi.local:8123", "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpc3MiOiI4YjBiNGRkYjY0MDk0MGVkOGY3YjRjM2JiYWVkYzNjZCIsImlhdCI6MTc2NzQyODEyNywiZXhwIjoyMDgyNzg4MTI3fQ.A4NT1PHvBep7t7SM1xuBiIa_jBdX5FNJKaSVRkrAdpg")
    }

    Connections {
        target: subIntTemp
        ignoreUnknownSignals: true // Prevents the "non-existent property" error during startup
        onValueChanged: interior_temperature = Math.round(subIntTemp.value)
    }

    Connections {
        target: subIntHum
        ignoreUnknownSignals: true
        onValueChanged: interior_humidity = Math.round(subIntHum.value)
    }

    Connections {
        target: subExtTemp
        ignoreUnknownSignals: true
        onValueChanged: exterior_temperature = Math.round(subExtTemp.value)
    }

    Timer {
        interval: 1000; running: true; repeat: true; triggeredOnStart: true
        onTriggered: {
            interior_text.text = interior_temperature + "° " + interior_humidity + "%"
            exterior_text.text = Qt.formatDateTime(new Date(), "dd MMM ") + exterior_temperature + "°"
            time.text = Qt.formatDateTime(new Date(), "hh:mm")
        }
    }

    FontLoader { id: localFont; source: "DejaVuSans.ttf" }

    Item {
        property int speed: 600
        property var easing: Easing.InOutCirc
        id: container
        y: 30
        clip: true
        anchors.left: parent.left
        anchors.right: parent.right
        height: fontMetrics.height

        FontMetrics {
            id: fontMetrics
            font.family: localFont.name
            font.pointSize: 70
        }

        Text {
            id: exterior_text
            y: 3
            color: "white"
            anchors.horizontalCenter: parent.horizontalCenter
            text: ""
            font.family: localFont.name
            font.pointSize: 65; font.bold: false
        }

        Image {
            id: home_icon
            height: 65
            fillMode: Image.PreserveAspectFit
            source: "home.svg"
            anchors.bottom: interior_text.baseline
            anchors.left: parent.left
        }

        Text {
            id: interior_text
            color: "white"
            height: fontMetrics.height
            horizontalAlignment: Text.AlignHCenter
            anchors.top: exterior_text.bottom
            anchors.left: home_icon.right
            anchors.right: parent.right
            text: ""
            font.family: localFont.name
            font.pointSize: 65; font.bold: false
        }

        SequentialAnimation {
            running: true
            loops: Animation.Infinite
            NumberAnimation { target: exterior_text; property: "y"; from: 3; to: -fontMetrics.height; duration: container.speed; easing.type: container.easing }
            PauseAnimation { duration: 3000 }
            NumberAnimation { target: exterior_text; property: "y"; from: -fontMetrics.height; to: 3; duration: container.speed; easing.type: container.easing }
            PauseAnimation { duration: 7000 }
        }
    }

    Text {
        id: time
        color: "white"
        y: 120
        anchors.horizontalCenter: parent.horizontalCenter
        font.family: localFont.name
        font.pointSize: 130; font.bold: false
        text: ""
    }
}
