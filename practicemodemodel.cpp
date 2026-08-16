/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#include "practicemodemodel.h"

PracticeModeModel::PracticeModeModel(QObject *parent)
    : QObject{parent}
{
}

void PracticeModeModel::start()
{
    // Update the variables to the first letter of the alphabet ('A') and allow the user to start inputting the combination
    currentPracticeIndex = 0;
    currentLetter = keys[currentPracticeIndex];
    if(showMorseCode)
        currentMorseCode = morseCodeAlphabet.value(currentLetter);
    else
        currentMorseCode = "";

    currentUserInput = "";
    emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
    emit enablePracticeButtons();

    practiceStarted = true;
}

void PracticeModeModel::updateUserInput(QString newChar)
{
    // As long as practice is active, allow for input to be put in
    if(practiceStarted){
        currentUserInput += newChar;
        emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
    }
}

void PracticeModeModel::nextLetter()
{
    // Confirm the users input
    if(currentUserInput != morseCodeAlphabet.value(currentLetter)){
        emit showErrorMessage("Your input doesn't match the correct morse code!");
        currentUserInput = "";
        emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
        return;
    }


    // Update the labels if the input is correct
    currentPracticeIndex = (currentPracticeIndex + 1) % 26;

    currentLetter = keys[currentPracticeIndex];

    if(showMorseCode)
        currentMorseCode = morseCodeAlphabet.value(currentLetter);
    else
        currentMorseCode = "";
    currentUserInput = "";

    emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
}

void PracticeModeModel::reset()
{
    // Put the variables back to default and update the labels accordingly.
    currentPracticeIndex = 0;
    currentLetter = "";
    currentMorseCode = "";
    currentUserInput = "";
    practiceStarted = false;
    emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
}

void PracticeModeModel::updateMorseCodeCheck()
{
    if(showMorseCode){
        showMorseCode = false;
        currentMorseCode = "";
        emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
    }
    else{
        showMorseCode = true;
        currentMorseCode = morseCodeAlphabet.value(currentLetter);
        emit updatePracticeLabels(currentLetter, currentMorseCode, currentUserInput);
    }
}
