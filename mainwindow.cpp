#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QPixmap>
#include <QMessageBox>
#include <QVector>
#include <QKeyEvent>



void MainWindow::video(){
    if (!ui->groupBox->layout()) {
        QVBoxLayout *layout = new QVBoxLayout(ui->groupBox);
        layout->setContentsMargins(0, 0, 0, 0);
        ui->groupBox->setLayout(layout);
    }
    Video = new QVideoWidget(ui->groupBox);
    ui->groupBox->layout()->addWidget(Video);
    Video->setVisible(false);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    data = new UserData(this);
    Player = new QMediaPlayer(this);
    Audio = new QAudioOutput(this);
    Video = nullptr;
    video();
    Player->setAudioOutput(Audio);
    Player->setVideoOutput(Video);
    ui->pushButton_Play_Pause->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->pushButton_Stop->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    ui->pushButton_Seek_Forward->setIcon(style()->standardIcon(QStyle::SP_MediaSeekForward));
    ui->pushButton_Seek_Backward->setIcon(style()->standardIcon(QStyle::SP_MediaSeekBackward));
    ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
    ui->horizontalSlider_Volume->setMinimum(0);
    ui->horizontalSlider_Volume->setMaximum(100);
    ui->horizontalSlider_Volume->setValue(30);

    ui->unLock->hide();


    floatingWidget = new QWidget(this);
    floatingWidget->setWindowFlags(Qt::Tool);
    floatingWidget->setFixedSize(220, 440);


    ui->PlayList->setParent(floatingWidget);
    ui->add_PlayList->setParent(floatingWidget);


    QVBoxLayout *layout = new QVBoxLayout(floatingWidget);
    layout->addWidget(ui->PlayList);
    layout->addWidget(ui->add_PlayList);

    floatingWidget->setLayout(layout);

    floatingWidget->hide();

    msg = new QSystemTrayIcon(QIcon(":/app/icon/icon/329_kxU_icon.ico"),this);
    msg->show();

    msg->showMessage(
        "🎉 Hey, Welcome!",
        "I'm Dev (Hamdan)! Just wanted to drop by and say hi. Enjoy exploring the app!",
        QSystemTrayIcon::Information
        );



    Audio->setVolume(ui->horizontalSlider_Volume->value()/100.0);

    connect(Player, &QMediaPlayer::durationChanged, this, &MainWindow::durationChanged);
    connect(Player, &QMediaPlayer::positionChanged, this, &MainWindow::positionChanged);

    connect(ui->horizontalSlider_Duration, &QSlider::sliderPressed, this, [=](){
        userIsSeeking = true;
    });

    connect(ui->horizontalSlider_Duration, &QSlider::sliderReleased, this, [=](){
        userIsSeeking = false;
        Player->setPosition(ui->horizontalSlider_Duration->value() * 1000);
    });


    ui->horizontalSlider_Duration->setRange(0,Player->duration()/1000);

    if(data->retriveDataBackground() == ""){
        bg.load(":/img/background/backgrounds/pexels-lilartsy-1213447.jpg");
        if (bg.isNull()) {
            QMessageBox::critical(this,"Background Error","There was an error in loading background.\nPlease contact developer for further support!.\n"
                                                            "You will be able to run Media Player and stream videos but no backgrounds will be shown");
        }
    }else{
        bg.load(data->retriveDataBackground());
    }



}


MainWindow::~MainWindow()
{
    delete Player;
    delete Audio;
    delete Video;
    delete msg;
    delete ui;
    delete data;
}

//Once QMediaPlayer has successfully determined the total
//duration of the loaded video, it emits the durationChanged(qint64 duration)
//signal. The duration argument of this signal is the total length of the video in milliseconds.

void MainWindow::durationChanged(qint64 duration)
{
    mDuration = duration/1000;
    ui->horizontalSlider_Duration->setMaximum(mDuration);
}

//As the video plays, the QMediaPlayer continuously emits the positionChanged(qint64 position)
//signal. The position argument is the current playback position in milliseconds.

void MainWindow::positionChanged(qint64 duration)//This slot is executed frequently during playback
{
    if (!userIsSeeking) {
        ui->horizontalSlider_Duration->setValue(duration / 1000);
        updateDuration(duration / 1000);
    }
}


void MainWindow::updateDuration(qint64 duration) //This function is responsible for formatting the
    //current and total times and displaying them on the labels:
{
    if(duration || mDuration){
        QTime CurrentTime((duration/3600)%60,(duration/60)%60,duration %60 ,(duration*1000)%1000);
        QTime TotalTime((mDuration/3600)%60,(mDuration/60)%60,mDuration %60 ,(mDuration*1000)%1000);
        QString format = "";
        if (mDuration > 3600) format = "hh:mm:ss";
        else  format = "mm:ss";


        ui->label_Current_Time->setText(CurrentTime.toString(format));
        ui->label_Total_Time->setText(TotalTime.toString(format));
    }
}


void MainWindow::on_horizontalSlider_Duration_valueChanged(int value)
{
    if (userIsSeeking) {
        Player->setPosition(value * 1000);
    }
}

void MainWindow::on_pushButton_Play_Pause_clicked()
{
    if(IS_Paused == true){
        ui->pushButton_Play_Pause->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
        Player->play();
        IS_Paused = false;
    }else{
        ui->pushButton_Play_Pause->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
        Player->pause();
        IS_Paused = true;
    }
}


void MainWindow::on_pushButton_Stop_clicked()
{
    Player->stop();
}


void MainWindow::on_pushButton_Volume_clicked()
{
    if(IS_Muted == false){
        IS_Muted = true;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
        Audio->setMuted(true);


    }else{
        IS_Muted = false;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
        Audio->setMuted(false);
    }
}


void MainWindow::on_horizontalSlider_Volume_valueChanged(int value)
{
    Audio->setVolume(value/100.0);
}


void MainWindow::on_actionOpen_triggered()
{
    QString filter =
        "All Supported Files (*.mp4 *.avi *.mkv *.mov *.wmv *.flv *.mp3 *.wav *.flac);;"
        "MP4 Files (*.mp4);;"
        "AVI Files (*.avi);;"
        "MKV Files (*.mkv);;"
        "MOV Files (*.mov);;"
        "WMV Files (*.wmv);;"
        "FLV Files (*.flv);;"
        "MP3 Files (*.mp3);;"
        "WAV Files (*.wav);;"
        "FLAC Files (*.flac);;"
        "All Files (*)";

    QString FileName = QFileDialog::getOpenFileName(this, tr("Select Video or Audio File"), "", filter);
    Player->setSource(QUrl(FileName));
    Video->setVisible(true);
    Video->show();
}


void MainWindow::on_pushButton_Seek_Backward_clicked()
{
    ui->horizontalSlider_Duration->setValue(ui->horizontalSlider_Duration->value() - 20);
    Player->setPosition(ui->horizontalSlider_Duration->value() * 1000);
}


void MainWindow::on_pushButton_Seek_Forward_clicked()
{
    ui->horizontalSlider_Duration->setValue(ui->horizontalSlider_Duration->value() + 20);
    Player->setPosition(ui->horizontalSlider_Duration->value() * 1000);
}

void MainWindow::on_speed_ComboBox_currentTextChanged(const QString &arg1)
{
    if(arg1 == "0.5x"){
        Player->setPlaybackRate(0.5);
    }else if(arg1 == "1.0x"){
        Player->setPlaybackRate(1.0);
    }else if(arg1 == "1.5x"){
        Player->setPlaybackRate(1.5);
    }else if(arg1 == "2.0x"){
        Player->setPlaybackRate(2.0);
    }else{

    }
}

void MainWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    if (!bg.isNull()) {
        painter.drawPixmap(rect(), bg);
    }
    QMainWindow::paintEvent(event);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    // Scale the background image to fill the new window size
    if (!bg.isNull()) {
        bg = bg.scaled(this->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    }
    QMainWindow::resizeEvent(event);
}

void MainWindow::on_actionCustom_Background_triggered()
{
    QString filename = QFileDialog::getOpenFileName(this,tr("Select Background"),"","JPG(*.jpg);;");
    data->addDataBackground(filename);
    bg.load(filename);
    if (bg.isNull()) {
        qDebug() << "Failed to load background image.";
    }
    update();
}


void MainWindow::on_actionChoose_Background_triggered()
{
    QLabel *loadingSplash = new QLabel("Loading backgrounds...", this);
    loadingSplash->setAlignment(Qt::AlignCenter);
    loadingSplash->setStyleSheet("background-color: rgba(0,0,0,150); color: white; font-size: 20px;");
    loadingSplash->setGeometry(rect());
    loadingSplash->show();
    loadingSplash->raise();
    QApplication::processEvents();

    Background *background = new Background(this);

    loadingSplash->hide();
    delete loadingSplash;

    background->setModal(true);
    connect(background, &Background::setBackground, this, [this](QString location){
        bg.load(location);
        data->addDataBackground(location);
        QApplication::processEvents();
        update();
    });
    background->exec();

    delete background;
}


void MainWindow::on_actionQt_triggered()
{
    QMessageBox::aboutQt(this,"About QT");
}


void MainWindow::on_actionDeveloper_triggered()
{
    QMessageBox::about(this,"About Developer", "<h3>About the Developer</h3>"
                        "<p><b>Hamdan</b> is a passionate developer specializing in <b>C++</b>, with practical experience in the <b>Qt framework</b>, <b>OpenGL graphics</b>, and <b>multimedia application development</b>.</p>"
                        "<p>Currently pursuing a Bachelor's degree in Artificial Intelligence, he focuses on building efficient, interactive, and visually dynamic software solutions.</p>"
                        "<p>This multimedia project demonstrates his ability to integrate graphics, audio, and user experience into a cohesive and high-performance application.</p>"
                        "<p style='margin-top:10px;'>© 2025 Hamdan. All rights reserved.</p>");
}


void MainWindow::on_actionC_triggered()
{
    QMessageBox::about(this,"About C++ in This Project","<h3>About C++ and Its Role in This Project</h3>"
                            "<p><b>C++</b> is a powerful, high-performance programming language widely used for system programming, application development, game engines, and real-time graphics. "
                            "Known for its speed, low-level memory control, and object-oriented features, C++ is ideal for building performance-critical and resource-efficient applications.</p>"
                            "<p>In this project, <b>C++</b> serves as the core language behind the logic, structure, and responsiveness of the multimedia application. "
                            "It is used to manage system resources, handle complex event-driven workflows, and integrate multimedia elements such as audio, video, and graphical interfaces with high efficiency.</p>"
                            "<p>By leveraging C++ in combination with the <b>Qt framework</b>, this project ensures smooth performance, real-time responsiveness, and a seamless user experience.</p>"
                            "<p style='margin-top:10px;'>© 2025 Hamdan. All rights reserved.</p>");
}


void MainWindow::on_actionPlay_List_triggered()
{
    if(ui->PlayList->isVisible()){
        floatingWidget->hide();
    }else{
        floatingWidget->show();
    }
}



void MainWindow::on_add_PlayList_clicked()
{
    QString filter = "All Supported Files (*.mp4 *.avi *.mkv *.mov *.wmv *.flv *.mp3 *.wav *.flac);;"
                     "MP4 Files (*.mp4);;"
                     "AVI Files (*.avi);;"
                     "MKV Files (*.mkv);;"
                     "MOV Files (*.mov);;"
                     "WMV Files (*.wmv);;"
                     "FLV Files (*.flv);;"
                     "MP3 Files (*.mp3);;"
                     "WAV Files (*.wav);;"
                     "FLAC Files (*.flac);;"
                     "All Files (*)";
    QVector<QString> filePath = QFileDialog::getOpenFileNames(this,tr("Select Video or Audio File"),"",filter);
    for(QString &A: filePath){
        QFileInfo info(A);
        QString fileName = info.fileName();
        QListWidgetItem *item = new QListWidgetItem(fileName,ui->PlayList);
        item->setData(Qt::UserRole,A);
    }
    connect(ui->PlayList,&QListWidget::itemClicked,this,&MainWindow:: on_PlayList_itemClicked);
}

void MainWindow:: on_PlayList_itemClicked(QListWidgetItem *item)
{
    QString path = item->data(Qt::UserRole).toString();
    Player->setSource(QUrl::fromLocalFile(path));
    Video->setVisible(true);
    Video->show();
    Player->play();
}



void MainWindow::on_actionExit_triggered()
{
    QApplication::exit();
}


void MainWindow::on_actionProject_triggered()
{
    QMessageBox::about(this, "About This Project",
                       "<h3>Media Player Project</h3>"
                       "<p>This project is a multimedia player built using <b>C++</b> and the <b>Qt framework</b>. It supports video and audio playback with essential controls like play, pause, stop, and fullscreen toggle.</p>"

                       "<h4>Key Features:</h4>"
                       "<ul>"
                       "<li>Supports multiple media formats (MP4, AAC, etc.)</li>"
                       "<li>Responsive video playback with smooth controls</li>"
                       "<li>Fullscreen and windowed mode switching</li>"
                       "<li>Custom UI built with Qt Widgets</li>"
                       "<li>Pause, play, and stop functionality</li>"
                       "<li>Volume control and mute options</li>"
                       "<li>Ability to change backgrounds dynamically</li>"
                       "</ul>"

                       "<p>The project leverages Qt's <i>QMediaPlayer</i> and <i>QVideoWidget</i> for multimedia management and rendering, ensuring efficient and seamless user experience.</p>"

                       "<p><b>Lab Engineer:</b> Sir Bakht<br>"
                       "<b>Instructor:</b> Sir Shahzad</p>"

                       "<p style='margin-top:10px;'>© 2025 Hamdan. All rights reserved.</p>"
                       );
}


void MainWindow::on_actionLock_triggered()
{
    QList<QPushButton*> allButtons = this->findChildren<QPushButton*>();
    for (QPushButton* button : allButtons) {
        if (button != ui->unLock) {
            button->setEnabled(false);
        }
    }
    QList<QAction*> allActions = this->findChildren<QAction*>();
    for (QAction* action : allActions) {
            action->setEnabled(false);
    }
    ui->horizontalSlider_Duration->setEnabled(false);
    ui->unLock->show();

}


void MainWindow::on_unLock_clicked()
{
    QList<QPushButton*> allButtons = this->findChildren<QPushButton*>();
    for (QPushButton* button : allButtons) {
        if (button != ui->unLock) {
            button->setEnabled(true);
        }
    }
    QList<QAction*> allActions = this->findChildren<QAction*>();
    for (QAction* action : allActions) {
        action->setEnabled(true);
    }
    ui->horizontalSlider_Duration->setEnabled(true);
    ui->unLock->hide();
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_F11) {
        if (isFullScreen()) {
            showNormal();
        } else {
            showFullScreen();
        }
    }
    else if (event->key() == Qt::Key_Escape) {
        if (isFullScreen()) {
            showNormal();
        } else {
            QMainWindow::keyPressEvent(event);
        }
    }
    else {
        QMainWindow::keyPressEvent(event);
    }
}



void MainWindow::on_actionShow_Background_triggered()
{
    if(!Video->isHidden() && !(Player->mediaStatus() == QMediaPlayer::NoMedia)){
        Video->setVisible(false);
        ui->actionShow_Background->setText("Show Video");
    }else{
        if(Player->mediaStatus() != QMediaPlayer::NoMedia){
            Video->setVisible(true);
        }

        ui->actionShow_Background->setText("Show Background");
    }

}


void MainWindow::on_actionFull_Screen_triggered()
{
    if(ui->actionFull_Screen->text() == "FullScreen (F11)"){
        showFullScreen();
        ui->actionFull_Screen->setText("Exit FullScreen (F11/ESC)");
        ui->pushButton_Seek_Backward->hide();
        ui->pushButton_Seek_Forward->hide();
        ui->pushButton_Stop->hide();
        ui->pushButton_Seek_Forward->hide();
        ui->speed_ComboBox->hide();
        ui->pushButton_Volume->hide();
        ui->horizontalSlider_Volume->hide();
        ui->pushButton_Play_Pause->hide();
        ui->Dev_Label->hide();
    }else{
        showNormal();
        ui->actionFull_Screen->setText("FullScreen (F11)");
        ui->pushButton_Seek_Backward->show();
        ui->pushButton_Seek_Forward->show();
        ui->pushButton_Stop->show();
        ui->pushButton_Seek_Forward->show();
        ui->speed_ComboBox->show();
        ui->pushButton_Volume->show();
        ui->horizontalSlider_Volume->show();
        ui->pushButton_Play_Pause->show();
        ui->Dev_Label->show();
    }
}


void MainWindow::on_actionDefault_Background_triggered()
{
    bg.load(":/img/background/backgrounds/pexels-lilartsy-1213447.jpg");
    data->addDataBackground(":/img/background/backgrounds/pexels-lilartsy-1213447.jpg");
    update();
}

