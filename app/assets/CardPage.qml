// SPDX-License-Identifier: MIT
// Shows one card. The full-screen barcode (issue #27) replaces the number view here.
import bb.cascades 1.4

Page {
    id: cardPage
    property variant cardId: 0
    property variant card: ({})

    onCardIdChanged: {
        card = _cards.card(cardId);
    }

    titleBar: TitleBar {
        title: card.name ? card.name : ""
    }

    Container {
        layout: DockLayout {}
        background: Color.White

        Container {
            horizontalAlignment: HorizontalAlignment.Center
            verticalAlignment: VerticalAlignment.Center

            Label {
                horizontalAlignment: HorizontalAlignment.Center
                text: card.number ? card.number : ""
                textStyle.base: SystemDefaults.TextStyles.BigText
                textStyle.color: Color.Black
            }
            Label {
                horizontalAlignment: HorizontalAlignment.Center
                text: card.issuer ? card.issuer : ""
                textStyle.color: Color.DarkGray
            }
        }
    }
}
