/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#ifndef PRACTICEMODEMODEL_H
#define PRACTICEMODEMODEL_H

// All needed includes
#include <QObject>
#include <QMap>

///
/// \brief The PracticeModeModel class - This class is used to handle all the backend logic for the practice mode. This class keeps
///  variables for the current letter, the morse code combination for that letter, and the current user input. This class takes in
///  signals from the MainWindow (view) class and updates the data accordingly, then sends back the needed information to update the
///  practice mode screen to reflect what the user needs to do.
///
class PracticeModeModel : public QObject
{
    Q_OBJECT

public:

    ///
    /// \brief PracticeModeModel - Constructor for the practice mode model class
    /// \param parent - Assigns it to QObject.
    ///
    explicit PracticeModeModel(QObject *parent = nullptr);

public slots:

    ///
    /// \brief start - A slot that responds to the user clicking 'start practice'. This sets all the variables to how they should be
    ///  at the start of test, and then sends a signal back to the 'view' class to update it's labels with the new information now that
    ///  we have started.
    ///
    void start();

    ///
    /// \brief updateUserInput - A slot that responds to the user inputing a new morse code char. The char is sent over and we add it
    ///  to the end of the currentUserInput variable, and then send a signal back to the 'view' to update the labels with the new info.
    /// \param newChar - The new morse code char to add the to currentUserInput variable.
    ///
    void updateUserInput(QString newChar);

    ///
    /// \brief nextLetter - A slot that responds to the user clicking 'next letter'. We first confirm that the user has inputted the correct
    ///  morse code combination for the previous letter before moving onto the next. When moving to the next, we just increment the variable
    ///  that tracks how far into practice we are, are then update the variables with the letter and morse code combination at that index in
    ///  the map, and emit a signal to update the labels.
    ///
    void nextLetter();

    ///
    /// \brief updateMorseCodeCheck - A slot that responds to the user unchecking the 'show morse code' check box in practice mode. This
    ///  makes it so that the morse code combination under the letter goes away, making it tougher on the user to complete practice mode.
    ///  This was a simple additional feature we added to try to let the user actually learn the morse code letters better, IF they want to.
    ///
    void updateMorseCodeCheck();

    ///
    /// \brief reset - A slot that resets the variables in the model when the user leaves the practice mode screen. This makes everything go
    ///  back to default so that when the user goes back to practice mode in the same session, the variables and labels will be ready to go.
    ///
    void reset();

signals:

    ///
    /// \brief updatePracticeLabels - A signal sent to the MainWindow 'view' class that updates all the labels in the practice screen
    ///  to accurately reflect the state of the practice model. We chose to make one big signal for all labels, instead of 3 separate
    ///  signals because we figured we can just send out all 3 at the same time, as we are updating them as needed always.
    /// \param newLetter - String of the letter to display.
    /// \param newMorseCode - String of the morse code combination of that letter.
    /// \param newUserInput - String being stored in the currentUserInput variable.
    ///
    void updatePracticeLabels(QString newLetter, QString newMorseCode, QString newUserInput);

    ///
    /// \brief showErrorMessage - A signal that is sent to the 'view' class that pops up a QMessageBox. This is used when the user puts in
    ///  the wrong morse code combination, as we don't let them continue with practice until they put in the correct morse code combination.
    /// \param errorMessage - A string of the message we want to display
    ///
    void showErrorMessage(QString errorMessage);

    ///
    /// \brief enablePracticeButtons - A signal sent to the 'view' to enable the game buttons on the practice screen, used once the user
    ///  clicks 'start practice'.
    ///
    void enablePracticeButtons();

private:

    // A map of the morse code alphabet
    QMap<QString, QString> morseCodeAlphabet = {
        {"A", ".-"}, {"B", "-..."}, {"C", "-.-."}, {"D", "-.."}, {"E", "."}, {"F", "..-."},
        {"G", "--."}, {"H", "...."}, {"I", ".."}, {"J", ".---"}, {"K", "-.-"}, {"L", ".-.."},
        {"M", "--"}, {"N", "-."}, {"O", "---"}, {"P", ".--."}, {"Q", "--.-"}, {"R", ".-."},
        {"S", "..."}, {"T", "-"}, {"U", "..-"}, {"V", "...-"}, {"W", ".--"}, {"X", "-..-"},
        {"Y", "-.--"}, {"Z", "--.."}
    };

    // A list of all the keys in the morse code alphabet. Needed b/c QMap doesn't allow indexing at a specific number, so we index
    // into this, and then grab the value at the key in the map.
    QList<QString> keys = morseCodeAlphabet.keys();

    // String variables to track the letter, morse code combination, and user input.
    QString currentLetter;
    QString currentMorseCode;
    QString currentUserInput;

    // int to track progress through test mode
    int currentPracticeIndex;

    // bool to track if practice is in progress
    bool practiceStarted = false;

    // bool to track whether or not to show the morse code combination under the letter
    bool showMorseCode = true;

};


#endif // PRACTICEMODEMODEL_H
