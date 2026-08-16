/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// All needed includes
#include <QMainWindow>
#include <Box2D/Box2D.h>
#include <QTimer>
#include <practicemodemodel.h>
#include <testmodemodel.h>
#include <morsemodel.h>
#include <QMessageBox>
#include <QKeyEvent>
#include <QRandomGenerator>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

///
/// \brief The MainWindow class - This class is our 'view' class. The MainWindow class handles all the user inputs to the program
///  and sends out signals to the correct model to update the game state, then a signal is sent back from the model to let this view
///  class know how to update. Because we have multiple different model classes, we had to be very careful about where signals were
///  being sent, as well as organized, as this file handles the connections for all the screens, and all the models.
///
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    ///
    /// \brief MainWindow - Constructor for the MainWindow 'view' class.
    /// \param parent - Used to assign to a QWidget
    ///
    MainWindow(QWidget *parent = nullptr);

    ///
    /// \brief ~MainWindow - Destructor for the MainWindow 'view' class. Deletes all the model class objects we made.
    ///
    ~MainWindow();

public slots:

    // Slots used for the start screen

    ///
    /// \brief changeScreenPractice - A slot that simply changes the current index of the QStackedWidget that changes the
    ///  screen from the welcome screen to the practice screen.
    ///
    void changeScreenPractice();

    ///
    /// \brief changeScreenTest - A slot that simply changes the current index of the QStackedWidget that changes the
    ///  screen from the welcome screen to the practice screen.
    ///
    void changeScreenTest();

    // Slots used for the PRACTICE mode

    ///
    /// \brief enablePracticeButtons - A slot that is called once the user has started practice mode. Before starting, the
    ///  game buttons will be disabled, this enables them.
    ///
    void enablePracticeButtons();

    ///
    /// \brief changePracticeLabels - A slot that is used to update the labels in the practice mode with the new information
    ///  from the practice model. When a variable changes in the practice model, we send over all the needed variables to correctly
    ///  update the labels on the screen. This can be used for updating the labels to a new letter once the user completes a letter,
    ///  or even when the user inputs a new letter, and we just send over all the variables at once to keep it all in one slot.
    /// \param newLetter - The new letter to display.
    /// \param newMorseCode - The new morse code pattern to display.
    /// \param newUserInput - The current user input ( dots and dashes ).
    ///
    void changePracticeLabels(QString newLetter, QString newMorseCode, QString newUserInput);

    ///
    /// \brief sendNewDashPractice - A slot that is called when the user clicks the 'dash' button in practice. This then sends out the
    ///  signal 'sendDotOrDashPractice' with a dash to add to the user input. After the user input is updated, the model sends back the
    ///  new variables and we use 'changePracticeLabels' to update accordingly.
    ///
    void sendNewDashPractice();

    ///
    /// \brief sendNewDotPractice - A slot that is called when the user clicks the 'dot' button in practice. This then sends out the
    ///  signal 'sendDotOrDashPractice' with a dot to add to the user input. After the user input is updated, the model sends back the
    ///  new variables and we use 'changePracticeLabels' to update accordingly.
    ///
    void sendNewDotPractice();

    ///
    /// \brief practiceBackClicked - A slot that resets the practice model, and then changes the QStackedWidget current index back
    ///  to the welcome screen.
    ///
    void practiceBackClicked();



    // Slots used for the TEST mode

    ///
    /// \brief enableTestButtons - A slot that simple enables the game buttons for test mode. This is called when the user starts a test,
    ///  because before then the buttons are disabled to not allow user input at an unexpected time.
    ///
    void enableTestButtons();

    ///
    /// \brief disableTestButtons - A slot that is called when the user ends a game or loses a game. This slot simply disables the game
    ///  buttons in test mode again so that when they go back into test mode after losing, they can't input morse code before we are ready
    ///  for it.
    ///
    void disableTestButtons();

    ///
    /// \brief changeTestLabel - A slot that simply changes the user input label in test mode. This is called whenever the user inputs
    ///  a new morse letter into test mode to notify them of what they have currently inputted.
    /// \param newUserInput - A string of the new user input.
    ///
    void changeTestLabel(QString newUserInput);

    ///
    /// \brief testStarted - A slot that is called when the user clicks 'start test'. This slots checks which difficulty the user has
    ///  selected using the check boxes on the left side of the program, and then sets the currentDifficulty map in the test model to
    ///  the map correlated to that difficulty. We ensure the user has selected only one difficulty. Once they start, we get rid of
    ///  some unneeded game buttons, and start the asteroids coming down at a random 'x' value.
    ///
    void testStarted();

    ///
    /// \brief createNewAsteroid - A slot that gets a random 'x' value on the GraphicsView and then sends the signal 'createAsteroidInView'
    ///  with that x,y coordinate pair to create a falling asteroid at that spot in the GraphicsView.
    ///
    void createNewAsteroid();

    ///
    /// \brief sendNewDashTest - A slot that responds to the 'dash' button being clicked in the test mode. This slot simply emits the
    ///  signal 'sendDashOrDotTest' with a new dash to add to the user input.
    ///
    void sendNewDashTest();

    ///
    /// \brief sendNewDotTest - A slot that responds to the 'dot' button being clicked in the test mode. This slot simply emits the
    ///  signal 'sendDashOrDotTest' with a new dot to add to the user input.
    ///
    void sendNewDotTest();

    ///
    /// \brief testBackClicked - A slot that responds to the user clicking 'back' in test mode. This simply sets the current index
    ///  of the QStackedWidget back to the welcome screen, as well as resets the test model, graphics view, and updates the buttons
    ///  on the test mode screen to be correct for if the user goes back into test mode after leaving.
    ///
    void testBackClicked();

    ///
    /// \brief updateGameStatusLabel - A slot that updates the label at the top of the test screen when the user inputs a wrong morse
    ///  code combination. When the user guesses a wrong morse code combination in the test mode,they shouldn't lose. They only lose
    ///  when the asteroid hits the ground. So on a wrong guess, just update the status label with 'Wrong!' for 1 second.
    /// \param newLabel
    ///
    void updateGameStatusLabel(QString newLabel);

    ///
    /// \brief gameEndScreen - A slot that simply changes the current index of the QStackedWidget to the index of the game over screen.
    ///  No reseting of anything is done here, done on other clicks later.
    ///
    void gameEndScreen();

    ///
    /// \brief victoryEndScreen - A slot that simply changes the current index of the QStackedWidget to the index of the victory screen.
    /// Again, no reseting done here, happens on other clicks.
    ///
    void victoryEndScreen();



    // Slots used by multiple signals from multiple models

    ///
    /// \brief errorMessage - Used to pop up a QMessageBox when the user has bad input or when we need to guide the user. This is used
    ///  to pop up messages from both the test and practice models.
    /// \param errorMessage - A string of the message we want to pop up.
    ///
    void errorMessage(QString errorMessage);


signals:

    // Signals used for input in both practice and test mode

    ///
    /// \brief spacePressed
    ///
    void spacePressed();

    ///
    /// \brief spaceReleased
    ///
    void spaceReleased();



    // Signals used for the practice mode

    ///
    /// \brief sendDashOrDotPractice - A signal sent to update the user input variable in the practice model.
    /// \param newChar - A string of the new char we are adding to the user input. Either a dot or a dash.
    ///
    void sendDashOrDotPractice(QString newChar);

    ///
    /// \brief resetPracticeModel - A signal that is sent to the practice model to call its 'reset' method, which makes its
    /// varaibles blank and ready to be used again upon a user entering practice mode again.
    ///
    void resetPracticeModel();



    // Signals used for the test mode

    ///
    /// \brief startTestMode - A signal that is sent to the test model upon the user clicking 'start test'. This assigns the test session
    ///  a difficulty and randomizes the order of the letters for the desired difficulty.
    /// \param difficulty - An int to represent the difficulty (0 - easy, 1 - hard, 2 - harder)
    ///
    void startTestMode(int difficulty);

    ///
    /// \brief sendDashOrDotTest - A signal that is sent to the test model to update it's user input variable with the new char that the
    ///  user has just inputed.
    /// \param newChar - The new char to add to the user input variable.
    ///
    void sendDashOrDotTest(QString newChar);

    ///
    /// \brief resetTestModel - A signal that is sent to the test model to call its 'reset' method, which resets variables back to default,
    ///  allowing the user to start another test in the same session.
    ///
    void resetTestModel();

    ///
    /// \brief createAsteroidInView - A signal that is sent to the AsteroidsView to create an asteroid at a desired x, y location. Called
    ///  once we confirm the user has input the correct morse code combination from the current falling asteroid.
    /// \param x - The desired 'x' value of the asteroid (randomized).
    /// \param y - The desired 'y' value of the asteroid (always right above the graphics view)
    ///
    void createAsteroidInView(int x, int y);

    ///
    /// \brief startAsteroidSimulation - A signal that is sent to AsteroidsView that sets up its timer to call its 'updateWorld' method
    ///  at ~60fps. We don't want to start the physics engine until the user has started the test.
    ///
    void startAsteroidSimulation();

    ///
    /// \brief resetAsteroidsView - A signal that is sent to AsteroidsView to reset itself, which includes reseting variables to default,
    ///  getting rid of everything on the GraphicsScene, and getting rid of everything in the Box2d b2World.
    ///
    void resetAsteroidsView();

private slots:

    // Slots only used in the MainWindow class to go between screens on the QStackedWidget. All 4 are the buttons in the game over and
    // victory screens to move to other parts of the program. These buttons are where we handle the reseting of the test model and
    // graphics view.
    void on_backToTest_clicked();
    void on_backToWelcome_clicked();
    void on_playAgain_clicked();
    void on_backToPractice_clicked();

    void on_historyBackButton_clicked();
    void on_learnMoreButton_clicked();

private:

    // Pointers to the classes we are going to need.
    Ui::MainWindow *ui;
    PracticeModeModel *practiceModeModel;
    TestModeModel *testModeModel;
    MorseModel *morseModel;

    ///
    /// \brief keyPressEvent - A method that is used to make the MorseModel work, which allows the user to input morse code using
    ///  timing with the space bar, instead of just using the buttons.
    /// \param event
    ///
    void keyPressEvent(QKeyEvent *event);

    ///
    /// \brief keyReleaseEvent - A method that is used to make the MorseModel work, which allows the user to input morse code using
    ///  timing with the space bar, instead of just using the buttons.
    /// \param event
    ///
    void keyReleaseEvent(QKeyEvent *event);

    ///
    /// \brief testStartedUpdateButtons - A method that is called when the user starts a test to get rid of some of the UI buttons that
    ///  the user no longer needs to look at or have in the way while completing the test.
    ///
    void testStartedUpdateButtons();

    ///
    /// \brief testEndedUpdateButtons - A method that is called when the user switched screens on the QStackedWidget after a test,
    ///  which updatesmsome buttons to be available for when the user enters back into the test mode.
    ///
    void testEndedUpdateButtons();

};
#endif // MAINWINDOW_H
