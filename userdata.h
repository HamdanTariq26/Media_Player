#ifndef USERDATA_H
#define USERDATA_H

#include <QObject>
#include <Qstring>


class UserData : public QObject
{
    Q_OBJECT
public:
    explicit UserData(QObject *parent = nullptr);
    void addDataBackground(QString path);
    QString retriveDataBackground();

signals:

private:
};

#endif // USERDATA_H
