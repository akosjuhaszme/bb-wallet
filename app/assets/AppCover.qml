// SPDX-License-Identifier: MIT
import bb.cascades 1.4

SceneCover {
    id: cover
    property variant card: ({})
    property int favouriteId: 0
    property int cardCount: 0
    property int barcodeWidth: 0
    property int barcodeHeight: 0

    function reload() {
        favouriteId = _cards.favouriteCardId();
        card = _cards.favouriteCard();
        cardCount = _cards.cardCount();
        renderBarcode();
    }

    function renderBarcode() {
        if (!favouriteId || !card.format || card.format == "none"
                || barcodeWidth <= 0 || barcodeHeight <= 0) {
            barcodeView.image = null;
            barcodeView.visible = false;
            return;
        }
        var image = _barcodes.image(card.format, card.number, barcodeWidth, barcodeHeight);
        barcodeView.image = image;
        barcodeView.visible = image ? true : false;
    }

    onCreationCompleted: {
        _cards.cardsChanged.connect(cover.reload);
        reload();
    }

    content: Container {
        background: cover.favouriteId ? Color.create(cover.card.colorHex) : Color.Black
        layout: StackLayout {}
        leftPadding: ui.du(2)
        rightPadding: ui.du(2)
        topPadding: ui.du(2)
        bottomPadding: ui.du(2)

        Label {
            text: cover.favouriteId ? cover.card.name : qsTr("Wallet10")
            textStyle.base: SystemDefaults.TextStyles.BigText
            textStyle.color: Color.White
            multiline: true
            horizontalAlignment: HorizontalAlignment.Center
        }
        Label {
            visible: cover.favouriteId && cover.card.issuer != ""
            text: cover.card.issuer
            textStyle.color: Color.White
            horizontalAlignment: HorizontalAlignment.Center
        }
        Label {
            visible: !cover.favouriteId
            text: qsTr("%1 cards").arg(cover.cardCount)
            textStyle.color: Color.White
            horizontalAlignment: HorizontalAlignment.Center
        }
        Container {
            id: barcodeArea
            visible: cover.favouriteId
            layout: DockLayout {}
            horizontalAlignment: HorizontalAlignment.Fill
            layoutProperties: StackLayoutProperties {
                spaceQuota: 1
            }
            attachedObjects: [
                LayoutUpdateHandler {
                    onLayoutFrameChanged: {
                        cover.barcodeWidth = Math.floor(layoutFrame.width);
                        cover.barcodeHeight = Math.floor(layoutFrame.height);
                        cover.renderBarcode();
                    }
                }
            ]
            ImageView {
                id: barcodeView
                horizontalAlignment: HorizontalAlignment.Center
                verticalAlignment: VerticalAlignment.Center
                scalingMethod: ScalingMethod.None
            }
        }
    }
}
