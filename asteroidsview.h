/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#ifndef ASTEROIDSVIEW_H
#define ASTEROIDSVIEW_H

// All needed includes
#include <QApplication>
#include <Box2D/Box2D.h>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QGraphicsProxyWidget>
#include <QKeyEvent>
#include <QLabel>
#include <QMovie>
#include <QRandomGenerator>
#include <QString>
#include <QTimer>

///
/// \brief The AsteroidsView class - This class is being promoted to a graphics view on the test mode screen that actually
///  draws and manages the falling asteroids in the game. This class handles the box2d world and bodies, as well as the
///  corresponding QGraphicsPixmapItems, which are the asteroid png's to represent the box2d bodies on the graphics view.
///  This class has mostly slots as it is just reacting to signals sent from the test mode model, but does have one signal
///  to notify when the user has lost.
///
class AsteroidsView : public QGraphicsView {
    Q_OBJECT

public:

    ///
    /// \brief AsteroidsView - Constructor for the AsteroidsView class.
    /// \param parent - Assigns to QWidget
    ///
    explicit AsteroidsView(QWidget *parent = nullptr);

public slots:

    ///
    /// \brief createAsteroid - A slot that creates an asteroid at a desired x,y position. This creation includes making the
    ///  b2Body, as well as a QGraphicsPixmapItem to represent that b2Body.
    /// \param x - the desired 'x' value of the asteroid.
    /// \param y - the desired 'y' value of the asteroid.
    ///
    void createAsteroid(int x, int y);

    ///
    /// \brief updateListOfLetters - A slot that takes in a list of string letters and updates the variable stored in this
    ///  class called 'letters'. This list is used to put the correct letter on thr falling asteroid.
    /// \param newLetters - The list of string letters to update the variable to.
    ///
    void updateListOfLetters(QList<QString> newLetters);

    ///
    /// \brief startSimulation - A slot that reacts to the user clicking 'start test'. It simply starts a timer on the default
    ///  time (20) which continuously calls updateWorld on the box2d world.
    ///
    void startSimulation();

    ///
    /// \brief updateWorld - A slot that steps through the box2d simulation and then updates the QGraphicsPixmapItems to
    ///  the correct position based on where the correlating box2d body moved to in the step. If a projectile is active, we
    ///  also update the position of the png representing that. We scale that motion up to make the projectile quicker, which
    ///  is handled in this method.
    ///
    void updateWorld();

    ///
    /// \brief destroyAsteroid - A slot that destroys the asteroid at the first index of the graphicalAsteroids list and
    ///  the box2dAsteroids list, as well as the label that corresponds to the asteroid, stored in the graphicalCharLabels
    ///  list. After it is removed from the list, the asteroid will be gone on the next updateWorld call. This slot is also
    ///  where we handle launching a projectile (laser) at the asteroid before it's gone.
    ///
    void destroyAsteroid();

    ///
    /// \brief resetGame - A slot that resets the Graphics Scene and all items on it, as well as destroys all the bodies in
    ///  the box2d world, but does not destroy the actual b2World or the groundbox as that will be needed again if the user
    ///  goes back into test mode. It also stops the timer calling 'updateWorld'
    ///
    void resetGame();

    ///
    /// \brief updateSpeed - A slot that updates the speed that the timer is calling its 'timeout' signal. That signal is
    ///  connected to call 'updateWorld' on the specified timing.
    /// \param newSpeed - The new timing we want to set the timer to.
    ///
    void updateSpeed(int newSpeed);

signals:

    ///
    /// \brief AsteroidHitGround - A signal that is sent to the view to tell it that an asteroid has hit the ground and that
    ///  the game is over. The view responds by showing the 'game over' screen
    ///
    void AsteroidHitGround();

private:


    QGraphicsScene* scene;    
    QTimer* timer;

    // These 3 lists all represent the same 'asteroid'. Everything at index 'i' of these 3 lists is used to make up
    // asteroid 'i'. graphicalAsteroids is the png's that actually represent the b2Body on the scene. graphicalCharLabels
    // are the labels put on the asteroid to show which letter it represents. box2dAsteroids is the b2Body objects that
    // do the physics simulation.
    QList<QGraphicsPixmapItem*> graphicalAsteroids;
    QList<QGraphicsTextItem*> graphicalCharLabels;
    QList<b2Body*> box2dAsteroids;

    // World object
    b2World* world;

    // A b2Body object and a QGraphicsPixmapItem representing the projectile that shoots at the falling asteroids. Notice
    // this isn't a list. This moves quick enough that it will be initialized, shot, and destroyed, before the next one
    // is shot off, making a list not needed.
    b2Body* projectile;
    QGraphicsPixmapItem *projectileGraphics;

    // List of letters and currentIndex needed for the correct labels on falling asteroids
    QList<QString> letters;
    int currentIndex;

    // Used in the createProjectile method to note what y position the asteroid is destroyed at, to let the
    // projectile know how far to go before stopping
    float stopY;

    ///
    /// \brief createProjectile - A private method that is only called in the destroyAsteroid method. This method shoots
    ///  a 'projectile' (laser) at the falling asteroid from the city below. Because of the velocity cap on b2Body object,
    ///  we calculated how to correctly scale the png asteroid to the b2Body asteroid to make the png asteroid look like it
    ///  moves quicker.
    /// \param x - The starting 'x' value of the projectile.
    /// \param y - The starting 'y' value of the projectile.
    ///
    void createProjectile(int x, int y);
};

#endif // ASTEROIDSVIEW_H
