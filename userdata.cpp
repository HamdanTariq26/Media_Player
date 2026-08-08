#include "userdata.h"
#include <fstream>

UserData::UserData(QObject *parent)
    : QObject{parent}
{}

void UserData::addDataBackground(QString path)
{
    std::ofstream filePath;
    filePath.open("Background.txt",std::ios::out|std::ios::trunc);
    filePath << path.toStdString();
    filePath.close();
}

QString UserData::retriveDataBackground()
{
    std::ifstream filePath;
    std::string st_path;
    QString QPath;
    filePath.open("Background.txt",std::ios::in);
    std::getline(filePath,st_path);
    QPath = QString::fromStdString(st_path);
    return QPath;
}


