/**
 * CS 3505
 * A9 - An Educational App
 * Morse Code Application
 *
 * Team Good With Whatever
 * Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk
 * **/

#include "asteroidsview.h"


AsteroidsView::AsteroidsView(QWidget *parent) : QGraphicsView(parent), scene(new QGraphicsScene(this))
{
    setRenderHint(QPainter::Antialiasing);

    // Get screen parameters from graphics view
    QSize gvSize = viewport()->size();
    const int SCREEN_X = 0;
    const int SCREEN_Y = 0;
    const int SCREEN_WIDTH = gvSize.width();
    const int SCREEN_HEIGHT = gvSize.height();

    // Set the scene
    scene->setSceneRect(SCREEN_X, SCREEN_Y, SCREEN_WIDTH, SCREEN_HEIGHT);
    setScene(scene);

    // Load city skyline png
    QPixmap citySkylinePixmap(":/images/city_skyline.png");
    if (citySkylinePixmap.isNull()) {
        qWarning() << "Failed to load city_skyline.png";
        return;
    }

    // Display skyline png
    QGraphicsPixmapItem *skyline = new QGraphicsPixmapItem(citySkylinePixmap.scaled(800, 200));
    scene->addItem(skyline);
    skyline->setPos(-350, 180);

    // Initialie box2D world
    b2Vec2 gravity(0.0f, 10.0f);
    world = new b2World(gravity);

    // Define the ground body
    b2BodyDef groundBodyDef;
    groundBodyDef.position.Set(-350, 210);
    b2Body* groundBody = world->CreateBody(&groundBodyDef);

    // Define the ground box shape
    b2PolygonShape groundBox;
    groundBox.SetAsBox(300.0f, 1.0f);
    groundBody->CreateFixture(&groundBox, 0.0f);

    currentIndex = 0;
}


void AsteroidsView::startSimulation()
{

    // Initialize the 'timer' variable and connect its 'timeout' signal to our 'updateWorld'
    // method and start the timer.
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this](){
        updateWorld();
    });
    timer->start(20);
}

void AsteroidsView::createAsteroid(int x, int y)
{
    // Load asteroid png
    QPixmap asteroidPixmap(":/images/asteroid4px.png");
    if (asteroidPixmap.isNull()) {
        qWarning() << "Failed to load asteroid4px.png";
        return;
    }

    // Display asteroid png
    QGraphicsPixmapItem *asteroid = new QGraphicsPixmapItem(asteroidPixmap.scaled(80, 80));
    scene->addItem(asteroid);
    asteroid->setRotation(360);
    asteroid->setPos(x, y);

    // Display a letter over each asteroid
    QString letter = letters[currentIndex];
    QGraphicsTextItem *textItem = new QGraphicsTextItem(letter);
    currentIndex++;
    scene->addItem(textItem);

    textItem->setDefaultTextColor(Qt::white);
    textItem->setFont(QFont("Courier New", 30));
    textItem->setPos(x + 25, y + 20);


    // Define the dynamic body
    b2Body* body;
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(x, y);
    body = world->CreateBody(&bodyDef);

    // Define the dynamic box shape
    b2PolygonShape dynamicBox;
    dynamicBox.SetAsBox(1.0f, 1.0f);

    // Define the dynamic body fixture
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;
    body->CreateFixture(&fixtureDef);
    body->SetLinearVelocity(b2Vec2(0.0f, 10.0f));
    graphicalAsteroids.append(asteroid);
    graphicalCharLabels.append(textItem);
    box2dAsteroids.append(body);
}

void AsteroidsView::createProjectile(int x, int y)
{
    // Load laser png
    QPixmap lazerPixmap(":/images/lazer.png");
    if(lazerPixmap.isNull()){
        qWarning() << "Failed to load lazer.png";
        return;
    }

    // Display laser png
    projectileGraphics = new QGraphicsPixmapItem(lazerPixmap.scaled(20, 50));
    scene->addItem(projectileGraphics);
    projectileGraphics->setRotation(360);
    projectileGraphics->setPos(x, y);

    // Define the dynamic body
    b2BodyDef bodyDef;
    bodyDef.gravityScale = 0.0f;
    bodyDef.type = b2_dynamicBody;
    bodyDef.bullet = true;
    bodyDef.position.Set(x, 35);
    projectile = world->CreateBody(&bodyDef);

    // Define the dynamic box shape
    b2CircleShape dynamicBox;
    dynamicBox.m_radius = 0.5f;

    // Define the dynamic body fixture
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.0f;
    fixtureDef.restitution = 0.0f;
    projectile->CreateFixture(&fixtureDef);

    //Apply initial velocity to projectile upward
    projectile->SetLinearVelocity(b2Vec2(0.0f, -100.0f));
}

void AsteroidsView::updateWorld()
{
    // Step the box2d simulation using ->step on the world object we created in the constructor
    float32 timeStep = 1.0f / 60.0f;
    int32 velocityIterations = 6;
    int32 positionIterations = 2;
    world->Step(timeStep, velocityIterations, positionIterations);

    // Loop through the box2dAsteroids list. We can index into all 3 lists at 'i' to get all
    // the information we need to display the asteroid and label at the correct spot.
    for(int i = 0; i < box2dAsteroids.size(); i++){

        b2Body* body = box2dAsteroids[i];
        QGraphicsPixmapItem* asteroid = graphicalAsteroids[i];
        QGraphicsTextItem* textItem = graphicalCharLabels[i];

        b2Vec2 position = body->GetPosition();

        // If the asteroid at the current index is in the city, game is over
        if(position.y >= 130){
            emit AsteroidHitGround();
            resetGame();
        }

        // Get the position and angle of the b2body object
        float angle = body->GetAngle();
        int x = position.x;
        int y = position.y;

        // Set the asteroid png at that position and angle, as well as the character label.
        asteroid->setRotation(angle * 100 / b2_pi);
        asteroid->setPos(x, y);
        textItem->setPos(x + 25, y + 20);

        // If a projectile (laser) is currently out, update that position as well.
        if(projectile){

            // Get the position of the projectile
            b2Vec2 pos = projectile->GetPosition();

            float x = pos.x;
            float y = pos.y;

            // Scale the y position up by 8x so that it moves quicker
            float scaledY = y * 8;

            // If the scaled y position is underneath where the asteroid was destroyed, set the postion
            // of the projectile to there
            if(scaledY > stopY)
                projectileGraphics->setPos(x, scaledY + 70);
            // If it is not underneath the destroyed asteroid still, remove the item from the scene and b2World,
            // and then clear the 'projectileGraphics' and 'projectile' variables to be used for the next variable.
            else{
                scene->removeItem(projectileGraphics);
                delete projectileGraphics;
                projectileGraphics = nullptr;
                world->DestroyBody(projectile);
                projectile = nullptr;
            }
        }
    }
    scene->update();
}

void AsteroidsView::destroyAsteroid()
{
    if(graphicalAsteroids.isEmpty())
        return;

    // If a projectile is on the screen, destroy it and start the new one. Typically wont matter as the proejctile
    // will hit its target and destroy itself first.
    if(projectile){
        scene->removeItem(projectileGraphics);
        delete projectileGraphics;
        projectileGraphics = nullptr;
        world->DestroyBody(projectile);
        projectile = nullptr;
    }

    QGraphicsPixmapItem* first = graphicalAsteroids[0];
    QGraphicsTextItem* firstChar = graphicalCharLabels[0];

    float x = first->pos().x();
    float y = first->pos().y();
    float deg = first->rotation();

    // Mark down what 'y' value the asteroid was destroyed at for the projectiles use
    stopY = y;

    // Once we have cleared the projectile variables, make the new one.
    createProjectile(x + 40, 200);

    // Project a timing for how long it'll take projectile to get to the asteroid
    float projectileY = projectileGraphics->pos().y();
    float distance = abs(y - projectileY);
    int explosionTime = (distance / 7) * 10;

    // Make a single shot on that projected time to call the 'explosion' gif at that point,
    // as that will be when the laser hits the asteroid.
    QTimer::singleShot(explosionTime, this, [this, x, y, deg, first, firstChar](){

        // Once time has hit, remove the label and the normal asteroid
        scene->removeItem(first);
        scene->removeItem(firstChar);

        // Load the explosion GIF
        QMovie *explosionMovie = new QMovie(":/images/explosion.gif");
        if (!explosionMovie->isValid()) {
            qWarning() << "Failed to load explosion.gif";
            return;
        }

        // Use QLabel to display the gif
        QLabel *explosionLabel = new QLabel();
        explosionLabel->setMovie(explosionMovie);
        explosionLabel->setStyleSheet("background: transparent;");

        // Add the QLabel directly to the scene
        QGraphicsProxyWidget *explosionProxy = scene->addWidget(explosionLabel);
        explosionProxy->setTransform(QTransform::fromScale(0.34, 0.34));
        explosionProxy->setTransformOriginPoint(explosionProxy->boundingRect().center());
        explosionProxy->setRotation(deg);
        explosionProxy->setPos(x, y);

        // Play gif animation
        explosionMovie->start();

        // Have explosion image disapear after playing
        QTimer::singleShot(800, this, [this, explosionProxy](){
            scene->removeItem(explosionProxy);
            delete explosionProxy;
        });
    });

    // After all of it, remove the asteroids from the lists.
    graphicalAsteroids.removeFirst();
    graphicalCharLabels.removeFirst();
    box2dAsteroids.removeFirst();
}

void AsteroidsView::resetGame()
{
    // Reset simple variables
    currentIndex = 0;
    letters.clear();

    if(box2dAsteroids.size() == 0)
        return;

    // Remove all the graphical items from the scene
    for(int i = 0; i < box2dAsteroids.size(); i++){
        QGraphicsPixmapItem* asteroid = graphicalAsteroids[i];
        QGraphicsTextItem* textItem = graphicalCharLabels[i];

        scene->removeItem(asteroid);
        scene->removeItem(textItem);
    }

    // Remove the projectile graphics from the scene if it is active.
    scene->removeItem(projectileGraphics);

    // Clear the lists.
    graphicalAsteroids.clear();
    graphicalCharLabels.clear();
    box2dAsteroids.clear();

    // Remove all b2Body from the b2World, keep the world.
    b2Body* body = world->GetBodyList();
    while (body){
        b2Body* nextBody = body->GetNext();
        world->DestroyBody(body);
        body = nextBody;
    }

    timer->stop();
}

void AsteroidsView::updateSpeed(int newSpeed)
{
    // Start timer on any speed > 6.
    if(newSpeed < 6)
        newSpeed = 6;

    timer->start(newSpeed);
}

void AsteroidsView::updateListOfLetters(QList<QString> newLetters)
{
    letters = newLetters;
}

