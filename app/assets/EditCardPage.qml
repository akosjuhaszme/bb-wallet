// SPDX-License-Identifier: MIT
import bb.cascades 1.4

Page {
    id: editPage
    property variant cardId: 0
    property string colorHex: "#1e88e5"
    signal done()
    signal scanRequested()

    titleBar: TitleBar {
        title: editPage.cardId == 0 ? qsTr("Add card") : qsTr("Edit card")
        dismissAction: ActionItem {
            title: qsTr("Cancel")
            onTriggered: editPage.done()
        }
        acceptAction: ActionItem {
            title: qsTr("Save")
            onTriggered: editPage.save()
        }
    }

    actions: [
        ActionItem {
            title: qsTr("Scan barcode")
            imageSource: "asset:///images/ic_scan.png"
            ActionBar.placement: ActionBarPlacement.Signature
            onTriggered: editPage.scanRequested()
        }
    ]

    ScrollView {
        Container {
            leftPadding: ui.du(2)
            rightPadding: ui.du(2)
            topPadding: ui.du(2)
            bottomPadding: ui.du(2)

            Label {
                id: errorLabel
                visible: text != ""
                multiline: true
                textStyle.color: Color.Red
            }

            // Two ways to fill in the card number: scan it here, or type it below.
            Button {
                text: qsTr("Scan barcode")
                imageSource: "asset:///images/ic_scan.png"
                horizontalAlignment: HorizontalAlignment.Fill
                onClicked: editPage.scanRequested()
            }
            Label {
                text: qsTr("or type the card number below")
                horizontalAlignment: HorizontalAlignment.Center
                textStyle.base: SystemDefaults.TextStyles.SubtitleText
                bottomMargin: ui.du(2)
            }

            Label { text: qsTr("Name") }
            TextField {
                id: nameField
                hintText: qsTr("e.g. Coffee Club")
            }

            Label { text: qsTr("Issuer (optional)") }
            TextField {
                id: issuerField
                hintText: qsTr("Shop or company")
            }

            DropDown {
                id: formatDropDown
                title: qsTr("Barcode type")
                onCreationCompleted: {
                    var keys = _cards.formatKeys();
                    for (var i = 0; i < keys.length; ++i) {
                        var option = optionDefinition.createObject();
                        option.text = _cards.formatLabel(keys[i]);
                        option.value = keys[i];
                        formatDropDown.add(option);
                    }
                    formatDropDown.setSelectedIndex(0);
                }
                attachedObjects: [
                    ComponentDefinition {
                        id: optionDefinition
                        Option {}
                    }
                ]
            }

            Label { text: qsTr("Card number") }
            TextField {
                id: numberField
                hintText: qsTr("Digits or text encoded in the barcode")
            }

            DropDown {
                id: colorDropDown
                title: qsTr("Colour")
                Option { text: qsTr("Blue");   value: "#1e88e5"; selected: true }
                Option { text: qsTr("Red");    value: "#e53935" }
                Option { text: qsTr("Green");  value: "#43a047" }
                Option { text: qsTr("Orange"); value: "#fb8c00" }
                Option { text: qsTr("Purple"); value: "#8e24aa" }
                Option { text: qsTr("Teal");   value: "#00897b" }
                Option { text: qsTr("Grey");   value: "#757575" }
                Option { text: qsTr("Black");  value: "#212121" }
            }

            Label { text: qsTr("Notes (optional)") }
            TextArea {
                id: notesField
                preferredHeight: ui.du(15)
            }
        }
    }

    function selectByValue(dropDown, value) {
        for (var i = 0; i < dropDown.count(); ++i) {
            if (dropDown.at(i).value == value) {
                dropDown.setSelectedIndex(i);
                return true;
            }
        }
        return false;
    }

    function applyScan(number, format) {
        numberField.text = number;
        selectByValue(formatDropDown, format);
        errorLabel.text = "";
        if (nameField.text == "")
            nameField.requestFocus();
    }

    function load(id) {
        cardId = id;
        if (id == 0)
            return;
        var card = _cards.card(id);
        if (!card.name)
            return;
        nameField.text = card.name;
        issuerField.text = card.issuer;
        numberField.text = card.number;
        notesField.text = card.notes;
        selectByValue(formatDropDown, card.format);
        if (!selectByValue(colorDropDown, card.colorHex))
            colorHex = card.colorHex;
    }

    function save() {
        var format = formatDropDown.selectedOption ? formatDropDown.selectedOption.value : "";
        var color = colorDropDown.selectedOption ? colorDropDown.selectedOption.value : colorHex;
        var error = _cards.save({
            "id": cardId,
            "name": nameField.text,
            "issuer": issuerField.text,
            "number": numberField.text,
            "format": format,
            "colorHex": color,
            "notes": notesField.text
        });
        errorLabel.text = error;
        if (error == "")
            done();
    }
}
