#include "applicationui.h"

#include <bb/cascades/AbstractPane>
#include <bb/cascades/Application>
#include <bb/cascades/QmlDocument>

using namespace bb::cascades;

ApplicationUI::ApplicationUI(QObject *parent) :
    QObject(parent)
{
    QmlDocument *qml = QmlDocument::create("asset:///main.qml").parent(this);
    if (!qml->hasErrors()) {
        AbstractPane *root = qml->createRootObject<AbstractPane>();
        if (root) {
            Application::instance()->setScene(root);
        }
    }
}
