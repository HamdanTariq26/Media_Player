#include "background.h"
#include "ui_background.h"


Background::Background(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Background)
{
    ui->setupUi(this);
}

Background::~Background()
{
    delete ui;
}

void Background::on_backgroundbutton1_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-sohi-807598.jpg");
}


void Background::on_backgroundbutton2_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-umkreisel-app-1146134.jpg");
}




void Background::on_backgroundbutton3_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-tomfisk-2213443.jpg");
}


void Background::on_backgroundbutton4_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-pok-rie-33563-2049422.jpg");
}



void Background::on_backgroundbutton7_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-maoriginalphotography-1485894.jpg");
}




void Background::on_backgroundbutton8_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-lilartsy-1213447.jpg");
}


void Background::on_backgroundbutton5_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-iriser-1366957.jpg");
}


void Background::on_backgroundbutton6_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-george-desipris-1709038.jpg");
}


void Background::on_backgroundbutton12_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-francesco-ungaro-1525041.jpg");
}


void Background::on_backgroundbutton10_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-eberhardgross-1367192.jpg");
}


void Background::on_backgroundbutton11_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-baskincreativeco-1480807.jpg");
}


void Background::on_backgroundbutton13_clicked()
{
    emit setBackground(":/img/background/backgrounds/pexels-asadphoto-1456291.jpg");
}



