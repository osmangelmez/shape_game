#include "Game.h"
#include <math.h>
#define PI 3.14159265

void Game::run()
{
    m_window.create(sf::VideoMode(192, 1080), "Shape Game", sf::Style::Fullscreen );
    m_window.setFramerateLimit(144);
    SpawnPlayer();
    

    while (m_window.isOpen())
    {
        if (!start)
        {
            Start();
            sUserInput();
            dtUpdate();
        }
        else
        {
            if (m_player->cHealth->health > 0)
            {
                if (!isPaused)
                {
                    sEnemySpawner(1);
                    sMovement();
                    if(!damaged){ sCollision();}
                    addHealth(m_player);
                    bulletDespawn();
                    damagedUpdate();
                }
                sRender();
                sUserInput();
                dtUpdate();

                m_manager.update();



                m_currentFrame++;

            }
            else
            {

                sUserInput();

                // gameover screen
                GameOver();
            }
        }
        

    }
}

void Game::SpawnPlayer()
{
    std::shared_ptr<Entity> player = m_manager.addEntity("player");
    
    player->cTransform = std::make_shared<CTransform>(Vec2((m_window.getSize().x)/2, (m_window.getSize().y)/2), Vec2(0,0), 0);
    
    player->cShape = std::make_shared<CShape>(20.0f, 8, sf::Color::Black, sf::Color(0,255,0), 5.0f);
    player->cInput = std::make_shared<CInput>();
    player->cScore = std::make_shared<CScore>(0);
    player->cHealth = std::make_shared<CHealth>(3);
    player->cCollision = std::make_shared<CCollision>(player->cShape->circle.getRadius());
    m_player = player;
    m_player->cShape->circle.setPosition((m_window.getSize().x) / 2, (m_window.getSize().y) / 2);
}
void Game::sEnemySpawner(float sec)
{
    waiting += dt;
    if (waiting > sec)
    {
        srand(time(nullptr));
        int rndRad = rand() % 20 + 20;
        int rndPoint = rand() % 4 + 3;
        int ex = rand() % (m_window.getSize().x - 2 * rndRad) + rndRad;
        int ey = rand() % (m_window.getSize().y - 2 * rndRad) + rndRad;

        std::shared_ptr<Entity> enemy = m_manager.addEntity("enemy");

        Vec2 vel = { m_player->cShape->circle.getPosition().x - ex,m_player->cShape->circle.getPosition().y - ey };
        vel.normalize();
        vel *= m_enemySpeed;

        enemy->cTransform = std::make_shared<CTransform>(Vec2(ex, ey), vel, 0);
        enemy->cShape = std::make_shared<CShape>(rndRad, rndPoint, sf::Color::Black, sf::Color::Blue, 5.0f);
        enemy->cShape->circle.setOrigin(rndRad, rndRad);\
            enemy->cCollision = std::make_shared<CCollision>(enemy->cShape->circle.getRadius());

        waiting = 0;
    }

}
void Game::spawnSmallEnemy(std::shared_ptr<Entity> enemy)
{
    size_t angle = 360/enemy->cShape->circle.getPointCount();
    for (size_t i = 0;i<enemy->cShape->circle.getPointCount();i++)
    {
        float angle1 = enemy->cTransform->angle + (i * angle);
       
        float radian = angle1 * PI / 180;
        Vec2 velocity = { cosf(radian),sinf(radian)};
        velocity *= 100 * dt * m_enemySpeed;
        std::shared_ptr<Entity> smallEnemy = m_manager.addEntity("smallEnemy");
        smallEnemy->cTransform = std::make_shared<CTransform>(enemy->cTransform->pos, velocity, angle1);
        smallEnemy->cShape = std::make_shared<CShape>(enemy->cShape->circle.getRadius() / 2, enemy->cShape->circle.getPointCount(),
                                                      enemy->cShape->circle.getFillColor(), enemy->cShape->circle.getOutlineColor(),
                                                      enemy->cShape->circle.getOutlineThickness() / 2);
        smallEnemy->cLifSpan = std::make_shared<CLifespan>(1.0f);
        smallEnemy->cCollision = std::make_shared<CCollision>(smallEnemy->cShape->circle.getRadius());
    }
}

void Game::spawnBullet(std::shared_ptr<Entity> entity, const Vec2& target)
{

    std::shared_ptr<Entity> bullet = m_manager.addEntity("bullet");

    Vec2 targetVec = { target.x - m_player->cTransform->pos.x, target.y - m_player->cTransform->pos.y };
    targetVec.normalize();
    targetVec *= m_bulletSpeed;
    bullet->cTransform = std::make_shared<CTransform>(m_player->cTransform->pos, targetVec, 0);
    bullet->cShape = std::make_shared<CShape>(10, 8, sf::Color(255, 255, 255), sf::Color(255, 255, 255), 0);
    bullet->cLifSpan = std::make_shared<CLifespan>(m_lifeSpan);
    bullet->cCollision = std::make_shared<CCollision>(bullet->cShape->circle.getRadius());
    
}

void Game::bulletDespawn()
{
    for (std::shared_ptr<Entity> bullet : m_manager.getEntities("bullet"))
    {
        bullet->cLifSpan->remaining -= dt;
        if (bullet->cLifSpan->remaining < 0)
        {
            bullet->destroy();
        }
    }
    for (std::shared_ptr<Entity> enemy : m_manager.getEntities("smallEnemy"))
    {
        enemy->cLifSpan->remaining -= dt;
        enemy->cShape->circle.setOutlineColor(sf::Color(enemy->cShape->circle.getOutlineColor().r, enemy->cShape->circle.getOutlineColor().g, 
                                                        enemy->cShape->circle.getOutlineColor().b, 255*(enemy->cLifSpan->remaining / enemy->cLifSpan->total)));
        if (enemy->cLifSpan->remaining < 0)
        {
            enemy->destroy();
        }
    }
    
    if (m_player->cHealth->health <= 0)
    {
        for (std::shared_ptr<Entity> entity : m_manager.getAllEntities())
        {
            entity->destroy();
        }
    }
}

void Game::GameOver()
{
    sf::Text gameOver;
    sf::Font font;
    font.loadFromFile("OpenSans-Regular.ttf");
    sf::Text name("Game Over", font, 150);
    name.setOrigin(name.getGlobalBounds().width / 2, name.getGlobalBounds().height / 2);
    name.setPosition(m_window.getSize().x / 2, (m_window.getSize().y) / 3);

    sf::Text score("Your Score: "+ std::to_string(m_player->cScore->score), font, 50);
    score.setOrigin(score.getGlobalBounds().width / 2, score.getGlobalBounds().height / 2);
    score.setPosition(m_window.getSize().x / 2, name.getPosition().y + name.getCharacterSize()*2);
    sf::Text exit("Press ESC to Exit", font, 75);
    exit.setOrigin(exit.getGlobalBounds().width / 2, exit.getGlobalBounds().height / 2);
    exit.setPosition(m_window.getSize().x / 2, score.getPosition().y + score.getCharacterSize()*2);
    sf::Text restart("Press Space to Restart", font, 75);
    restart.setOrigin(restart.getGlobalBounds().width / 2, restart.getGlobalBounds().height / 2);
    restart.setPosition(m_window.getSize().x / 2, exit.getPosition().y + exit.getCharacterSize() * 2);

    showTime -=dt;

    m_window.clear();
    m_window.draw(name);
    m_window.draw(score);
    m_manager.getAllEntities().clear();
    if (showTime > 0)
    {
        m_window.draw(exit);
        m_window.draw(restart);
    }
    else if (0 > -nshowTime && -nshowTime > showTime)
    {
        showTime = 0.7f;
    }
    m_window.display();

    // restart
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        
        SpawnPlayer();
        m_player->cHealth->health = 3;
        m_player->cScore->score = 0;
        counter = 0;
        
    }
}
void Game::Start()
{
    sf::Font font;
    font.loadFromFile("OpenSans-Regular.ttf");

    sf::Text name("Shapes War", font, 150);
    name.setOrigin(name.getGlobalBounds().width / 2, name.getGlobalBounds().height / 2);
    name.setPosition(m_window.getSize().x / 2, (m_window.getSize().y) / 3);
    
    sf::Text fire("Left Mouse to Fire", font, 50);
    fire.setOrigin(fire.getGlobalBounds().width / 2, fire.getGlobalBounds().height / 2);
    fire.setPosition(m_window.getSize().x / 2, name.getPosition().y + name.getCharacterSize());
    sf::Text move("WASD to Move", font, 50);
    move.setOrigin(move.getGlobalBounds().width / 2, move.getGlobalBounds().height / 2);
    move.setPosition(m_window.getSize().x / 2, fire.getPosition().y + fire.getCharacterSize());
    sf::Text start("Press Space To Start", font, 75);
    start.setOrigin(start.getGlobalBounds().width / 2, start.getGlobalBounds().height / 2);
    start.setPosition(m_window.getSize().x / 2, move.getPosition().y + move.getCharacterSize()*2);
    
    showTime -= dt;
    
    
    m_window.clear();
    m_window.draw(name);
    if (showTime > 0)
    {
        m_window.draw(start);

    }
    else if (0 > -nshowTime && -nshowTime > showTime)
    {
        showTime = 0.7f;
    }
    m_window.draw(fire);
    m_window.draw(move);
    m_window.display();
}


void Game::sRender()
{
    m_window.clear();

    //entity render
    for (std::shared_ptr<Entity> entity : m_manager.getAllEntities())
    {
        entity->cTransform->angle += 100 * dt;
        entity->cShape->circle.setRotation(entity->cTransform->angle);
        m_window.draw(entity->cShape->circle);

    }
    //text render
    sf::Font font;
    font.loadFromFile("OpenSans-Regular.ttf");
    scoreText.setFillColor(sf::Color(255, 255, 255));
    scoreText.setString("Score:"+std::to_string(m_player->cScore->score));
    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setPosition(0, 0);

    healthText.setFillColor(sf::Color(255, 255, 255));
    healthText.setString("Health:" + std::to_string(m_player->cHealth->health));
    healthText.setFont(font);
    healthText.setCharacterSize(30);
    healthText.setPosition(0, scoreText.getCharacterSize());

    m_window.draw(healthText);
    m_window.draw(scoreText);

    m_window.display();
}

void Game::sMovement()
{
    //player movement
    m_player->cTransform->velocity = {0,0};
    if (m_player->cInput->up)
    {
        m_player->cTransform->velocity.y = -1;
    }
    if (m_player->cInput->down)
    {
        m_player->cTransform->velocity.y = 1;
    }
    if (m_player->cInput->right)
    {
        m_player->cTransform->velocity. x = 1;
    }
    if (m_player->cInput->left)
    {
        m_player->cTransform->velocity.x = -1;
    }

    m_player->cTransform->velocity.normalize();
    m_player->cTransform->velocity *= m_playerSpeed*dt*100;

    for (std::shared_ptr<Entity> entity : m_manager.getAllEntities())
    {
        entity->cTransform->pos += entity->cTransform->velocity;
        entity->cShape->circle.setPosition(entity->cTransform->pos.x, entity->cTransform->pos.y);

    }
    
}

void Game::sUserInput()
{
    sf::Event event;
    while (m_window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            m_window.close();
        }

        if (event.type == sf::Event::KeyPressed)
        {
            
            if (event.key.code == sf::Keyboard::W)
            {
                m_player->cInput->up = true;
            }
            if (event.key.code == sf::Keyboard::A)
            {
                m_player->cInput->left = true;
            }
            if (event.key.code == sf::Keyboard::S)
            {
                m_player->cInput->down = true;
            }
            if (event.key.code == sf::Keyboard::D)
            {
                m_player->cInput->right = true;
            }
        }

        if (event.type == sf::Event::KeyReleased)
        {
            // cloasing window

            
            {
                if (event.key.code == sf::Keyboard::Escape)
                {
                    m_window.close();
                }
            }

            // pauseing
            if (event.key.code == sf::Keyboard::P && !isPaused)
            {
                
                isPaused = true;
            }
            else if (event.key.code == sf::Keyboard::P && isPaused)
            {
                isPaused =false;
            }

            //start
            if (event.key.code == sf::Keyboard::Space)
            {

                start = true;
            }
            
            // player controll
            if (event.key.code == sf::Keyboard::W)
            {
                m_player->cInput->up = false;
            }
            if (event.key.code == sf::Keyboard::A)
            {
                m_player->cInput->left = false;
            }
            if (event.key.code == sf::Keyboard::S)
            {
                m_player->cInput->down = false;
            }
            if (event.key.code == sf::Keyboard::D)
            {
                m_player->cInput->right = false;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed)
        {
            if (event.key.code == sf::Mouse::Left)
            {
                spawnBullet(m_player, Vec2(event.mouseButton.x, event.mouseButton.y));
            }
        }

    }
}
void Game::addHealth(std::shared_ptr<Entity> entity)
{
    int a = entity->cScore->score / 10000;
    if (a > counter)
    {
        entity->cHealth->health += 1;
        counter += 1;
    }
    
}


void Game::damagedUpdate()
{
    if (damaged)
    {
        blink -= dt;
        if (blink < 0)
        {
            m_player->cShape->circle.setOutlineColor(sf::Color(0, 255, 0));
            blink = 0.9f;
            damaged = false;
        }

    }
}

void Game::damage(std::shared_ptr<Entity> entity)
{
    entity->cShape->circle.setOutlineColor(sf::Color(255, 0, 0));
    damaged = true;
    entity->cHealth->health -= 1;
}
void Game::sCollision()
{
    //collision player with walls

    if (m_player->cTransform->pos.x > m_window.getSize().x - m_player->cCollision->radius)
    {
        m_player->cTransform->pos.x = m_window.getSize().x - m_player->cCollision->radius;
    }
    if (m_player->cTransform->pos.x < +m_player->cCollision->radius)
    {
        m_player->cTransform->pos.x = m_player->cCollision->radius;
    }
    if (m_player->cTransform->pos.y > m_window.getSize().y - m_player->cCollision->radius)
    {
        m_player->cTransform->pos.y = m_window.getSize().y - m_player->cCollision->radius;
    }
    if (m_player->cTransform->pos.y < +m_player->cCollision->radius)
    {
        m_player->cTransform->pos.y = m_player->cCollision->radius;
    }
    //collision enemy
    for (std::shared_ptr<Entity> enemy : m_manager.getEntities("enemy"))
    {
        //bottom and top wall
        if (enemy->cTransform->pos.x > m_window.getSize().x - enemy->cCollision->radius || enemy->cTransform->pos.x < enemy->cCollision->radius)
        {
            enemy->cTransform->velocity.x *= -1;;
        }
        //right and left wall
        if (enemy->cTransform->pos.y > m_window.getSize().y - enemy->cCollision->radius || enemy->cTransform->pos.y < +enemy->cCollision->radius)
        {
            enemy->cTransform->velocity.y *= -1;
        }

        // player and enemy
        if ((m_player->cTransform->pos.dist(enemy->cTransform->pos) < (enemy->cCollision->radius + m_player->cCollision->radius))&& !damaged)
        {
            enemy->destroy();
            spawnSmallEnemy(enemy);
            damage(m_player);
            m_player->cTransform->pos = Vec2((m_window.getSize().x) / 2, (m_window.getSize().y) / 2);
        }
        //bullet and enemy
        for (std::shared_ptr<Entity> bullet : m_manager.getEntities("bullet"))
        {
            if (bullet->cTransform->pos.dist(enemy->cTransform->pos) < (enemy->cShape->circle.getRadius() + bullet->cShape->circle.getRadius()))
            {
                enemy->destroy();
                bullet->destroy();
                spawnSmallEnemy(enemy);
                m_player->cScore->score += enemy->cShape->circle.getPointCount() * 100;;
            }
        }
    }
    //small enemy
    for (std::shared_ptr<Entity> enemy : m_manager.getEntities("smallEnemy"))
    {
        //small enemy player
        if ((m_player->cTransform->pos.dist(enemy->cTransform->pos) < (enemy->cShape->circle.getRadius() + m_player->cShape->circle.getRadius()))&& !damaged)
        {
            enemy->destroy();
            damage(m_player);
            m_player->cTransform->pos = Vec2((m_window.getSize().x) / 2, (m_window.getSize().y) / 2);
        }
        // small enemy and bullet
        for (std::shared_ptr<Entity> bullet : m_manager.getEntities("bullet"))
        {
            if (bullet->cTransform->pos.dist(enemy->cTransform->pos) < (enemy->cShape->circle.getRadius() + bullet->cShape->circle.getRadius()))
            {
                enemy->destroy();
                bullet->destroy();
            }
        }
    }

}


void Game::dtUpdate()
{
    dt = dtClock.restart().asSeconds();
}
