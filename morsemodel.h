/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#ifndef MORSEMODEL_H
#define MORSEMODEL_H

#include <QObject>
#include <QTimer>
#include <QDebug>

///
/// \brief The MorseModel class is used to handle the input and timing of morse code sent through
/// the space bar.
///
class MorseModel : public QObject
{
    Q_OBJECT
public:
    ///
    /// \brief MorseModel constructor
    /// \param parent Assigns QObject parent for connections
    ///
    explicit MorseModel(QObject *parent = nullptr);

    ///
    ///  \brief MorseModel destructor, to get rid of 'new' timer
    ///
    ~MorseModel();

private:
    float time = 100;
    bool longSent = false;
    QTimer* timer;

public slots:
    ///
    ///@brief Begins holding morse signal
    ///
    void pressSpace();
    ///
    ///@brief Finishes morse character
    ///
    void releaseSpace();

signals:
    ///
    ///@brief Sends a dash or dot to be read by rest of program.
    ///
    void sendDashOrDot(QString newChar);
};

#endif // MORSEMODEL_H
