/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#include "morsemodel.h"

MorseModel::MorseModel(QObject *parent): QObject{parent}
{
    //When constructed, create a new timer to be used by rest of class
    timer = new QTimer(this);
    QObject::connect(timer, &QTimer::timeout, [this](){
        emit sendDashOrDot("-");
        longSent = true;
    });
    timer->setSingleShot(true);
}

void MorseModel::pressSpace()
{
    //Begin the timer to change longSent to true if held for proper amount of time.
    longSent = false;
    timer->start(time * 2);
}

void MorseModel::releaseSpace()
{
    //Stop the timer. If longSent is false, send a dot.
    timer->stop();
    if(!longSent)
        emit sendDashOrDot(".");
}

MorseModel::~MorseModel()
{
    delete timer;
}
