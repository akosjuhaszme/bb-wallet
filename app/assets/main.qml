import bb.cascades 1.4

NavigationPane {
    Page {
        titleBar: TitleBar {
            title: qsTr("Cards")
        }

        Container {
            layout: DockLayout {}

            Label {
                text: qsTr("No cards yet")
                horizontalAlignment: HorizontalAlignment.Center
                verticalAlignment: VerticalAlignment.Center
            }
        }

        actions: [
            ActionItem {
                title: qsTr("Add card")
                ActionBar.placement: ActionBarPlacement.OnBar
            }
        ]
    }
}
