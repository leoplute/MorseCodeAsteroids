/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      practiceModeModel(new PracticeModeModel(this)),
      testModeModel(new TestModeModel(this)),
      morseModel(new MorseModel(this))
    {

    ui = new Ui::MainWindow();
    ui->setupUi(this);

    // Set the first screen, the welcome screen, to be shown on launch
    ui->stackedWidget->setCurrentIndex(0);

    // Set buttons to correct state for launch
    ui->practiceDashBtn->setEnabled(false);
    ui->practiceDotBtn->setEnabled(false);
    ui->nextLetterBtn->setEnabled(false);

    ui->testDashBtn->setEnabled(false);
    ui->testDotBtn->setEnabled(false);
    ui->submitLetterBtn->setEnabled(false);
    ui->userInputTest->setEnabled(false);

    // Set up the game over screen
    QPixmap citySkylinePixmap(":/images/city_skyline_destroyed.png");
    if (citySkylinePixmap.isNull()) {
        qWarning() << "Failed to load city_skyline_destroyed.png";
        return;
    }

    QGraphicsScene *scene = new QGraphicsScene(this);
    ui->gameOverGraphicsView->setScene(scene);
    scene->setSceneRect(0, 0, 790, 690);

    QGraphicsPixmapItem *citySkyline = new QGraphicsPixmapItem(citySkylinePixmap.scaled(800, 200));
    ui->gameOverGraphicsView->scene()->addItem(citySkyline);
    citySkyline->setPos(0, 520);


    // MAIN SCREEN CONNECTS
    connect(ui->practiceButton,
            &QPushButton::clicked,
            this,
            &MainWindow::changeScreenPractice);

    connect(ui->testButton,
            &QPushButton::clicked,
            this,
            &MainWindow::changeScreenTest);


    // PRACTICE SCREEN CONNECTS
    connect(ui->startPracticeBtn,
            &QPushButton::clicked,
            practiceModeModel,
            &PracticeModeModel::start);

    connect(practiceModeModel,
            &PracticeModeModel::enablePracticeButtons,
            this,
            &MainWindow::enablePracticeButtons);

    connect(practiceModeModel,
            &PracticeModeModel::updatePracticeLabels,
            this,
            &MainWindow::changePracticeLabels);

    connect(ui->practiceDashBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::sendNewDashPractice);

    connect(ui->practiceDotBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::sendNewDotPractice);

    connect(this,
            &MainWindow::sendDashOrDotPractice,
            practiceModeModel,
            &PracticeModeModel::updateUserInput);

    connect(ui->nextLetterBtn,
            &QPushButton::clicked,
            practiceModeModel,
            &PracticeModeModel::nextLetter);

    connect(ui->practiceBackButton,
            &QPushButton::clicked,
            this,
            &MainWindow::practiceBackClicked);

    connect(this,
            &MainWindow::resetPracticeModel,
            practiceModeModel,
            &PracticeModeModel::reset);

    connect(practiceModeModel,
            &PracticeModeModel::showErrorMessage,
            this,
            &MainWindow::errorMessage);

    connect(ui->morseCodeCheckBox,
            &QCheckBox::checkStateChanged,
            practiceModeModel,
            &PracticeModeModel::updateMorseCodeCheck);

    connect(this,
            &MainWindow::spacePressed,
            morseModel,
            &MorseModel::pressSpace);

    connect(this,
            &MainWindow::spaceReleased,
            morseModel,
            &MorseModel::releaseSpace);

    // TEST Screen connects
    connect(ui->startTestBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::testStarted);

    connect(this,
            &MainWindow::startTestMode,
            testModeModel,
            &TestModeModel::start);

    connect(testModeModel,
            &TestModeModel::enableTestButtons,
            this,
            &MainWindow::enableTestButtons);

    connect(testModeModel,
            &TestModeModel::sendListOfLetters,
            ui->gameView,
            &AsteroidsView::updateListOfLetters);

    connect(this,
            &MainWindow::createAsteroidInView,
            ui->gameView,
            &AsteroidsView::createAsteroid);

    connect(this,
            &MainWindow::startAsteroidSimulation,
            ui->gameView,
            &AsteroidsView::startSimulation);

    connect(testModeModel,
            &TestModeModel::dropNewAsteroid,
            this,
            &MainWindow::createNewAsteroid);

    connect(ui->gameView,
            &AsteroidsView::AsteroidHitGround,
            this,
            &MainWindow::gameEndScreen);

    connect(testModeModel,
            &TestModeModel::disableTestButtons,
            this,
            &MainWindow::disableTestButtons);

    connect(ui->testBackBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::testBackClicked);

    connect(this,
            &MainWindow::resetTestModel,
            testModeModel,
            &TestModeModel::reset);

    connect(ui->submitLetterBtn,
            &QPushButton::clicked,
            testModeModel,
            &TestModeModel::nextLetter);

    connect(testModeModel,
            &TestModeModel::updateTestLabel,
            this,
            &MainWindow::changeTestLabel);

    connect(testModeModel,
            &TestModeModel::showErrorMessage,
            this,
            &MainWindow::errorMessage);

    connect(ui->testDashBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::sendNewDashTest);

    connect(ui->testDotBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::sendNewDotTest);

    connect(this,
            &MainWindow::sendDashOrDotTest,
            testModeModel,
            &TestModeModel::updateUserInput);

    connect(testModeModel,
            &TestModeModel::endGameScreen,
            this,
            &MainWindow::gameEndScreen);

    connect(testModeModel,
            &TestModeModel::victoryGameScreen,
            this,
            &MainWindow::victoryEndScreen);

    connect(testModeModel,
            &TestModeModel::sendDestroySignal,
            ui->gameView,
            &AsteroidsView::destroyAsteroid);

    connect(testModeModel,
            &TestModeModel::resetAsteroidView,
            ui->gameView,
            &AsteroidsView::resetGame);

    connect(testModeModel,
            &TestModeModel::updateTimerSpeed,
            ui->gameView,
            &AsteroidsView::updateSpeed);

    connect(this,
            &MainWindow::resetAsteroidsView,
            ui->gameView,
            &AsteroidsView::resetGame);

    connect(testModeModel,
            &TestModeModel::updateGameStatusLabel,
            this,
            &MainWindow::updateGameStatusLabel);


    // Connects used for the MorseModel input (space bar input)

    connect(morseModel,
            &MorseModel::sendDashOrDot,
            practiceModeModel,
            &PracticeModeModel::updateUserInput);

    connect(morseModel,
            &MorseModel::sendDashOrDot,
            testModeModel,
            &TestModeModel::updateUserInput);


}

MainWindow::~MainWindow()
{
    delete ui;
    // Delete the pointers to all the model classes.
    delete testModeModel;
    delete practiceModeModel;
    delete morseModel;
}

void MainWindow::changeScreenPractice()
{
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::changeScreenTest()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::errorMessage(QString errorMessage)
{
    QMessageBox::information(nullptr, "Error", errorMessage);
}

// SLOTS for Practice Mode below

void MainWindow::enablePracticeButtons()
{
    ui->practiceDashBtn->setEnabled(true);
    ui->practiceDotBtn->setEnabled(true);
    ui->nextLetterBtn->setEnabled(true);
}

void MainWindow::changePracticeLabels(QString newLetter, QString newMorseCode, QString newUserInput)
{
    ui->letterLabel->setText(newLetter);
    ui->morseCodeLabel->setText(newMorseCode);
    ui->userInputLabel->setText(newUserInput);
}

void MainWindow::sendNewDashPractice()
{
    emit sendDashOrDotPractice("-");
}

void MainWindow::sendNewDotPractice()
{
    emit sendDashOrDotPractice(".");
}

void MainWindow::sendNewDashTest(){
    emit sendDashOrDotTest("-");
}

void MainWindow::sendNewDotTest()
{
    emit sendDashOrDotTest(".");
}

void MainWindow::practiceBackClicked()
{
    emit resetPracticeModel();

    ui->practiceDashBtn->setEnabled(false);
    ui->practiceDotBtn->setEnabled(false);
    ui->nextLetterBtn->setEnabled(false);

    ui->stackedWidget->setCurrentIndex(0);
}

// SLOTS for Test Mode below

void MainWindow::enableTestButtons()
{
    ui->testDashBtn->setEnabled(true);
    ui->testDotBtn->setEnabled(true);
    ui->submitLetterBtn->setEnabled(true);
}

void MainWindow::disableTestButtons()
{
    ui->testDashBtn->setEnabled(false);
    ui->testDotBtn->setEnabled(false);
    ui->submitLetterBtn->setEnabled(false);
}

void MainWindow::changeTestLabel(QString newUserInput)
{
    if(ui->userInputTest->isEnabled())
        ui->userInputTest->setText(newUserInput);
}

void MainWindow::testStarted()
{

    // Check which difficulty the user wants, and confirm there is only one selection.

    QCheckBox* easyCheck = ui->easyCheck;
    QCheckBox* hardCheck = ui->hardCheck;
    QCheckBox* harderCheck = ui->harderCheck;


    if(easyCheck->isChecked() && !hardCheck->isChecked() && !harderCheck->isChecked()){
        // Easy is 0
        ui->userInputTest->setEnabled(true);
        emit startTestMode(0);
    }
    else if(!easyCheck->isChecked() && hardCheck->isChecked() && !harderCheck->isChecked()){
        // Hard is 1
        ui->userInputTest->setEnabled(true);
        emit startTestMode(1);
    }
    else if(!easyCheck->isChecked() && !hardCheck->isChecked() && harderCheck->isChecked()){
        // Harder is 2
        ui->userInputTest->setEnabled(false);
        emit startTestMode(2);
    }
    else if(!easyCheck->isChecked() && !hardCheck->isChecked() && !harderCheck->isChecked()){
        // no selections
        errorMessage("You must select a difficulty before the test begins");
        return;
    }
    else {
        // multiple selections
        errorMessage("Can not have 2 difficulties checked at the same time when starting");
        easyCheck->setChecked(false);
        hardCheck->setChecked(false);
        harderCheck->setChecked(false);
        return;
    }

    testStartedUpdateButtons();

    // Get a random x value, for y value put right above screen
    int x = QRandomGenerator::global()->bounded(-300, 310);
    emit createAsteroidInView(x, -300);
    emit startAsteroidSimulation();

}

void MainWindow::createNewAsteroid()
{
    // Get a random x value, Y value -300 (right above screen).
    int x = QRandomGenerator::global()->bounded(-300, 310);
    int y = -300;
    createAsteroidInView(x, y);
}

void MainWindow::testBackClicked()
{
    // Reset the model and asteroids view to default
    emit resetAsteroidsView();
    emit resetTestModel();
    testEndedUpdateButtons();

    // Reset the check marks
    ui->easyCheck->setChecked(false);
    ui->hardCheck->setChecked(false);
    ui->harderCheck->setChecked(false);

    // Reset buttons to be disabled
    ui->testDashBtn->setEnabled(false);
    ui->testDotBtn->setEnabled(false);
    ui->submitLetterBtn->setEnabled(false);

    // Change back to the welcome view
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::gameEndScreen()
{
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::victoryEndScreen()
{
    ui->stackedWidget->setCurrentIndex(4);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // If space pressed and not repeated, emit spacePressed
    if(event->key() == Qt::Key_Space){
        if(!event->isAutoRepeat())
            emit spacePressed();
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    // If space released and not repeated, emit spaceReleased
    if(event->key() == Qt::Key_Space){
        if(!event->isAutoRepeat())
            emit spaceReleased();
    }
}

void MainWindow::on_backToTest_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    emit resetTestModel();
    testEndedUpdateButtons();
}


void MainWindow::on_backToWelcome_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    emit resetTestModel();
    testEndedUpdateButtons();
}


void MainWindow::on_playAgain_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    emit resetTestModel();
    testEndedUpdateButtons();
}


void MainWindow::on_backToPractice_clicked()
{
    ui->stackedWidget->setCurrentIndex(3);
    emit resetTestModel();
    testEndedUpdateButtons();
}

void MainWindow::testStartedUpdateButtons()
{
    ui->easyCheck->setVisible(false);
    ui->hardCheck->setVisible(false);
    ui->harderCheck->setVisible(false);
    ui->startTestBtn->setVisible(false);
}

void MainWindow::testEndedUpdateButtons()
{
    ui->easyCheck->setVisible(true);
    ui->hardCheck->setVisible(true);
    ui->harderCheck->setVisible(true);
    ui->startTestBtn->setVisible(true);

    ui->easyCheck->setChecked(false);
    ui->hardCheck->setChecked(false);
    ui->harderCheck->setChecked(false);

    ui->gameStatusLabel->setText("");
}

void MainWindow::updateGameStatusLabel(QString newLabel)
{

    // When updating the game status label, only have it show for 1 second
    ui->gameStatusLabel->setText(newLabel);

    QTimer::singleShot(1000, this, [this](){
        ui->gameStatusLabel->setText("");
    });
}


void MainWindow::on_historyBackButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void MainWindow::on_learnMoreButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(5);
}

