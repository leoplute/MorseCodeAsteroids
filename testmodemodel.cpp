/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#include "testmodemodel.h"

TestModeModel::TestModeModel(QObject *parent)
    : QObject{parent}
{}

void TestModeModel::start(int difficulty)
{
    // Set variables upon starting
    currentlySelectedDifficulty = difficulty;
    currentScore = 0;

    // Depending on the difficulty, set the difficultMap/Keys variables to the correct Map of letters that will be used for
    // this session.
    switch(difficulty){
    case(0):
        selectedDifficultyMap = easyMorseAlphabet;
        selectedDifficultyKeys = easyKeys;
        break;

    case(1):
        selectedDifficultyMap = hardMorseAlphabet;
        selectedDifficultyKeys = hardKeys;
        break;

    case(2):
        selectedDifficultyMap = morseCodeAlphabet;
        selectedDifficultyKeys = wholeAlphabetKeys;
        break;
    }

    // Shuffle the keys so that when we randomly grab a
    std::shuffle(selectedDifficultyKeys.begin(), selectedDifficultyKeys.end(), *QRandomGenerator::global());
    progressThruRound = 0;

    // Use the shuffled list to grab the first letter and its morse code combination
    currentLetter = selectedDifficultyKeys[progressThruRound];
    currentMorseCode = selectedDifficultyMap.value(currentLetter);
    currentUserInput = "";

    // Emit signals now that test is ready to start
    emit sendListOfLetters(selectedDifficultyKeys);
    emit enableTestButtons();
    emit updateTestLabel(currentLetter);
}

void TestModeModel::updateUserInput(QString newChar)
{
    // Add the new char and emit the signal to update the label
    currentUserInput += newChar;
    emit updateTestLabel(currentUserInput);
}

void TestModeModel::nextLetter()
{
    // If the current user input is wrong, let them know and return out of the function
    if(currentUserInput != morseCodeAlphabet.value(currentLetter)){

        emit updateGameStatusLabel("Wrong!");
        currentUserInput = "";
        emit updateTestLabel(currentLetter);

        return;
    }

    // If its right, update the round index and speed
    progressThruRound++;
    speed--;
    emit updateTimerSpeed(speed);

    // Check if the user finished the test, if so reset and send them to victory screen.
    if(progressThruRound >= selectedDifficultyKeys.length()){
        emit victoryGameScreen();
        emit resetAsteroidView();
        reset();
        return;
    }

    // Update the variables with the new indexs information and emit signals to view and AsteroidsView
    currentLetter = selectedDifficultyKeys[progressThruRound];
    currentMorseCode = selectedDifficultyMap.value(currentLetter);
    currentUserInput = "";
    emit updateTestLabel(currentLetter);
    emit sendDestroySignal();
    emit dropNewAsteroid();

}

void TestModeModel::reset()
{
    // Reset all variables to default and emit signals to let view know.
    currentScore = 0;
    progressThruRound = 0;
    currentLetter = "";
    currentMorseCode = "";
    currentUserInput = "";
    selectedDifficultyMap.clear();
    selectedDifficultyKeys.clear();
    speed = 20;

    emit disableTestButtons();
    emit updateTestLabel(currentUserInput);
}
