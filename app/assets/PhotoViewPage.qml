// SPDX-License-Identifier: MIT
import bb.cascades 1.4

Page {
    id: photoViewPage
    property alias imageSource: imageView.imageSource
    
    titleBar: TitleBar {
        title: qsTr("Photo")
        dismissAction: ActionItem {
            title: qsTr("Close")
            onTriggered: navigationPane.pop()
        }
    }

    Container {
        background: Color.Black
        layout: DockLayout {}
        ScrollView {
            scrollViewProperties {
                overScrollEffectMode: OverScrollEffectMode.None
                pinchToZoomEnabled: true
                minContentScale: 1.0
                maxContentScale: 5.0
            }
            ImageView {
                id: imageView
                scalingMethod: ScalingMethod.AspectFit
                horizontalAlignment: HorizontalAlignment.Center
                verticalAlignment: VerticalAlignment.Center
            }
        }
    }
}
