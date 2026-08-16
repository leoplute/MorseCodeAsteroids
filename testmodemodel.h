/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#ifndef TESTMODEMODEL_H
#define TESTMODEMODEL_H

// All needed includes
#include <QObject>
#include <QMap>
#include <QRandomGenerator>

///
/// \brief The TestModeModel class - This class is used to handle all the backend logic for the test
///  mode. This class takes in input from the MainWindow (view) class and updates its variables
///  currentLetter, currentMorseCode, and currentUserInput. This class keeps more maps of morse code
///  alphabets due to the fact that upon difficulty selection, each map correlates to a certain difficulty.
///  This class not only sends signals back to update the view, but also sends signals to the AsteroidsView
///  as we must control that only in test mode.
///
class TestModeModel : public QObject
{
    Q_OBJECT
public:

    ///
    /// \brief TestModeModel - Constructor for the TestModeModel class
    /// \param parent - Assigns to QObject
    ///
    explicit TestModeModel(QObject *parent = nullptr);

public slots:

    ///
    /// \brief start - A slot that takes in a int that specifies the difficulty, and then assigns the selectedDifficultyMap map and
    ///  selectedDifficulyKeys list to the correct map and list correlating to that difficulty. After we assign the correct map and list,
    ///  we shuffle the list of keys to get a random order, and start the game by sending signals to both the MainWindow (view) and
    ///  AsteroidsView.
    /// \param difficulty - an int to describe the difficulty ( 0 - easy, 1 - hard, 2 - harder ).
    ///
    void start(int difficulty);

    ///
    /// \brief updateUserInput - A slot that simply adds the param char (either a dot or dash) to the end of the user input and emits
    ///  a signal to update the view.
    /// \param newChar - the char to add to the currentUserInput variable.
    ///
    void updateUserInput(QString newChar);

    ///
    /// \brief nextLetter - A slot that confirms that the currentUserInput variable matches the morse code combination of the
    ///  currentLetter. Once confirmed, we update the variables currentLetter, currentMorseCode, and currentUserInput goes back to
    ///  default (nothing). We also update variables like speed, which we send to AsteroidsView to speed up the falling asteroids as
    ///  the round goes on. We also check if the user has completed the test, and if so, send them to a victory screen.
    ///
    void nextLetter();

    ///
    /// \brief reset - A slot that resets all the variables back to default so that if a user goes back into test mode in the same session,
    ///  the variables are updated to reflect a fresh game. We also send out some signals to update the VIEW, but not the AsteroidsView, we
    ///  do that with it's own slot and signal fro the view.
    ///
    void reset();

signals:

    ///
    /// \brief updateTestLabel - A signal that is sent to the view that updates the label in test mode to show the current letter and
    ///  the current user input as you input more and more.
    /// \param newChar - String of the new char to put on the label.
    ///
    void updateTestLabel(QString newChar);

    ///
    /// \brief dropNewAsteroid - A signal that is sent to AsteroidsView which creates a new Asteroid at a random 'x' and drops it.
    ///
    void dropNewAsteroid();

    ///
    /// \brief showErrorMessage - A signal we send to the view to use QMessageBox to give the user a pop up box when they put
    ///  in unexpected behavior.
    /// \param error - String of the message we want to display to the user.
    ///
    void showErrorMessage(QString error);

    ///
    /// \brief endGameScreen - A signal sent to the view that simply changes the current index of the QStackedWidget to the index
    ///  of the end game screen.
    ///
    void endGameScreen();

    ///
    /// \brief victoryGameScreen - A signal sent to the view that simply changes the current index of the QStackedWidget to the
    ///  index of the victory screen.
    ///
    void victoryGameScreen();

    ///
    /// \brief enableTestButtons - A signal sent to the view to tell it that a test has started and to enable the game buttons to allow
    ///  the user to input morse code and click the 'next letter' button.
    ///
    void enableTestButtons();

    ///
    /// \brief disableTestButtons - A signal sent to the view to tell it that a test has ended and to disable the game buttons to not allow
    ///  the user to input morse code and click the 'next letter' button.
    ///
    void disableTestButtons();

    ///
    /// \brief sendDestroySignal - A signal that is sent to AsteroidsView to destroy the asteroid falling down the screen. This signal is
    ///  sent once we confirm that the user has input the correct morse code combination for the falling letter
    ///
    void sendDestroySignal();

    ///
    /// \brief resetAsteroidView - A signal sent to AsteroidsView to reset the scene completely. This is called whenever the user leaves the test
    ///  mode screen so that when the enter back in, none of the old information from the previous test is still on the screen.
    ///
    void resetAsteroidView();

    ///
    /// \brief updateTimerSpeed - A signal sent to the AsteroidsView to update the speed at which the timer is emitting its 'timeout' signal and
    ///  therefore calling updateWorld quicker.
    /// \param newSpeed - An int of the new speed to update the timer to.
    ///
    void updateTimerSpeed(int newSpeed);

    ///
    /// \brief sendListOfLetters - A signal that is sent to AsteroidsView to update its list of letters after we know what the difficulty the user
    ///  has selected. We need to send the AsteroidsView the list of letters so that we can put the correct letters on the falling asteroids.
    /// \param letters
    ///
    void sendListOfLetters(QList<QString> letters);

    ///
    /// \brief updateGameStatusLabel - A signal that is sent to the VIEW to update the game status label. The only times we update this label is to
    ///  tell the user they have guessed wrong on the falling asteroid and to guess again before it hits the ground.
    /// \param newLabel
    ///
    void updateGameStatusLabel(QString newLabel);

private:

    // Strings to keep track of current letter, morse code, and user input
    QString currentLetter;
    QString currentMorseCode;
    QString currentUserInput;

    // Empty map and list of keys that will be assigned upon a difficulty being selected.
    QMap<QString, QString> selectedDifficultyMap;
    QList<QString> selectedDifficultyKeys;

    // More variables used
    int currentlySelectedDifficulty;
    int currentScore;
    int progressThruRound;
    int speed = 20;

    // Whole alphabet (used for 'harder' mode)
    QMap<QString, QString> morseCodeAlphabet = {
        {"A", ".-"}, {"B", "-..."}, {"C", "-.-."}, {"D", "-.."}, {"E", "."}, {"F", "..-."},
        {"G", "--."}, {"H", "...."}, {"I", ".."}, {"J", ".---"}, {"K", "-.-"}, {"L", ".-.."},
        {"M", "--"}, {"N", "-."}, {"O", "---"}, {"P", ".--."}, {"Q", "--.-"}, {"R", ".-."},
        {"S", "..."}, {"T", "-"}, {"U", "..-"}, {"V", "...-"}, {"W", ".--"}, {"X", "-..-"},
        {"Y", "-.--"}, {"Z", "--.."}
    };
    QList<QString> wholeAlphabetKeys = morseCodeAlphabet.keys();

    // Easy alphabet for 'easy' mode. Only morse code's with < 3 chars.
    QMap<QString, QString> easyMorseAlphabet = {
        {"A", ".-"}, {"E", "."}, {"I", ".."},
        {"M", "--"}, {"N", "-."}, {"T", "-"}
    };
    QList<QString> easyKeys = easyMorseAlphabet.keys();

    // Hard alphabet used for 'hard' mode. Only morse code's with < 4 chars.
    QMap<QString, QString> hardMorseAlphabet = {
        {"A", ".-"}, {"D", "-.."}, {"E", "."}, {"G", "--."}, {"I", ".."},
        {"K", "-.-"}, {"M", "--"}, {"N", "-."}, {"O", "---"}, {"R", ".-."},
        {"S", "..."}, {"T", "-"}, {"U", "..-"}, {"W", ".--"}
    };
    QList<QString> hardKeys = hardMorseAlphabet.keys();
};

#endif // TESTMODEMODEL_H
