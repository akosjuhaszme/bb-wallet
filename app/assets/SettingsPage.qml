/* Copyright (c) 2024 Wallet10 authors.
 * SPDX-License-Identifier: MIT
 */
import bb.cascades 1.4

Page {
    titleBar: TitleBar {
        title: qsTr("Settings")
    }

    Container {
        topPadding: ui.du(3)
        leftPadding: ui.du(3)
        rightPadding: ui.du(3)

        Label {
            text: qsTr("General")
            textStyle.base: SystemDefaults.TextStyles.SubtitleText
            topMargin: ui.du(2)
        }

        Container {
            layout: StackLayout { orientation: LayoutOrientation.LeftToRight }
            verticalAlignment: VerticalAlignment.Center
            
            Label {
                text: qsTr("Ask for points after showing a card")
                layoutProperties: StackLayoutProperties { spaceQuota: 1 }
                verticalAlignment: VerticalAlignment.Center
            }

            ToggleButton {
                checked: _cards.promptAfterUse
                onCheckedChanged: {
                    _cards.promptAfterUse = checked;
                }
                verticalAlignment: VerticalAlignment.Center
            }
        }

        Divider { }

        Label {
            text: qsTr("Sort cards")
            textStyle.base: SystemDefaults.TextStyles.SubtitleText
            topMargin: ui.du(2)
        }

        DropDown {
            title: qsTr("Sort order")
            Option {
                text: qsTr("By name")
                value: "name"
                selected: _cards.sortMode == "name"
            }
            Option {
                text: qsTr("By issuer")
                value: "issuer"
                selected: _cards.sortMode == "issuer"
            }
            Option {
                text: qsTr("Most used first")
                value: "used"
                selected: _cards.sortMode == "used"
            }
            onSelectedValueChanged: {
                _cards.sortMode = selectedValue;
            }
        }
    }
}
