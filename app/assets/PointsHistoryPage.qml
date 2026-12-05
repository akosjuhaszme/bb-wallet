// SPDX-License-Identifier: MIT
// Points changes of one card, newest first.
import bb.cascades 1.4

Page {
    id: historyPage
    property variant cardId: 0

    onCardIdChanged: {
        historyModel.clear();
        var items = _cards.pointsHistory(cardId);
        historyModel.append(items);
        emptyLabel.visible = items.length == 0;
    }

    titleBar: TitleBar {
        title: qsTr("Points history")
    }

    Container {
        layout: DockLayout {}
        ListView {
            dataModel: ArrayDataModel {
                id: historyModel
            }
            listItemComponents: [
                ListItemComponent {
                    type: ""
                    StandardListItem {
                        title: (ListItemData.delta > 0 ? "+" : "") + ListItemData.delta
                        description: Qt.formatDateTime(new Date(ListItemData.createdAt), "yyyy-MM-dd hh:mm")
                        status: qsTr("Balance: %1").arg(ListItemData.balanceAfter)
                    }
                }
            ]
        }
        Label {
            id: emptyLabel
            visible: false
            text: qsTr("No points changes yet.")
            horizontalAlignment: HorizontalAlignment.Center
            verticalAlignment: VerticalAlignment.Center
        }
    }
}
