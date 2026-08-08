#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <QDialog>


namespace Ui {
class Background;
}

class Background : public QDialog
{
    Q_OBJECT

public:
    explicit Background(QWidget *parent = nullptr);
    ~Background();

signals:

   void setBackground(QString imgLocation);

private slots:
    void on_backgroundbutton1_clicked();

    void on_backgroundbutton2_clicked();

    void on_backgroundbutton3_clicked();

    void on_backgroundbutton4_clicked();

    void on_backgroundbutton7_clicked();

    void on_backgroundbutton8_clicked();

    void on_backgroundbutton5_clicked();

    void on_backgroundbutton6_clicked();

    void on_backgroundbutton12_clicked();

    void on_backgroundbutton10_clicked();

    void on_backgroundbutton11_clicked();

    void on_backgroundbutton13_clicked();

private:
    Ui::Background *ui;
};

#endif // BACKGROUND_H
