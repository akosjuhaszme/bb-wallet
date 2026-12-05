#ifndef APPLICATIONUI_H
#define APPLICATIONUI_H

#include <QObject>

class ApplicationUI : public QObject
{
    Q_OBJECT

public:
    explicit ApplicationUI(QObject *parent = 0);
};

#endif
