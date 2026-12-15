// SPDX-License-Identifier: MIT
import bb.cascades 1.4

Page {
    id: photoPage
    property variant navPane
    property string source: ""
    titleBar: TitleBar {
        title: qsTr("Photo")
        dismissAction: ActionItem {
            title: qsTr("Close")
            onTriggered: photoPage.navPane.pop()
        }
    }
    Container {
        background: Color.Black
        layout: DockLayout {}
        ScrollView {
            horizontalAlignment: HorizontalAlignment.Fill
            verticalAlignment: VerticalAlignment.Fill
            scrollViewProperties.pinchToZoomEnabled: true
            scrollViewProperties.maxContentScale: 5.0
            scrollViewProperties.minContentScale: 1.0
            ImageView {
                imageSource: photoPage.source
                scalingMethod: ScalingMethod.AspectFit
                horizontalAlignment: HorizontalAlignment.Center
                verticalAlignment: VerticalAlignment.Center
            }
        }
    }
}
