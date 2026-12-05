/* Copyright (c) 2013, 2014 BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "applicationui.h"
#include "BarcodeImage.h"

#include <bb/cascades/AbstractPane>
#include <bb/cascades/Application>
#include <bb/cascades/QmlDocument>

using namespace bb::cascades;

ApplicationUI::ApplicationUI(QObject *parent) :
    QObject(parent)
{
    BarcodeImage *barcodeImage = new BarcodeImage(this);
    QmlDocument *qml = QmlDocument::create("asset:///main.qml").parent(this);
    if (!qml->hasErrors()) {
        qml->setContextProperty("barcodeImageProvider", barcodeImage);
        AbstractPane *root = qml->createRootObject<AbstractPane>();
        if (root) {
            Application::instance()->setScene(root);
        }
    }
}
