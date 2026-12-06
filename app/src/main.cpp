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

#include <QLocale>
#include <QTranslator>

#include <bb/cascades/Application>

using namespace bb::cascades;

Q_DECL_EXPORT int main(int argc, char **argv)
{
    Application app(argc, argv);
    // Needed by the default QSettings() used for preferences.
    QCoreApplication::setOrganizationName("Wallet10");
    QCoreApplication::setApplicationName("Wallet10");
    QTranslator translator;
    const QString locale = QLocale().name();
    const QString catalog = QString::fromLatin1("wallet10_%1").arg(locale);
    if (translator.load(catalog, "app/native/translations")
        || translator.load(QString::fromLatin1("wallet10_%1").arg(locale.left(2)),
                           "app/native/translations"))
        app.installTranslator(&translator);
    ApplicationUI mainApp;
    return Application::exec();
}
