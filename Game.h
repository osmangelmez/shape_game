#pragma once
#include <SFML/Graphics.hpp>

#include "EntityManager.h"
class Game
{
	sf::RenderWindow m_window;
	sf::Clock dtClock;
	
	
 	EntityManager m_manager;
	std::shared_ptr<Entity> m_player;
	std::shared_ptr<Entity> m_enemy;
	sf::Text scoreText;
	sf::Text healthText;
	
	size_t m_currentFrame = 0;
	float m_playerSpeed = 4.0f;
	float m_enemySpeed = 2.0f;
	float m_bulletSpeed = 6.0f;
	float m_lifeSpan = 1.0f;
	float dt = 0;
	float waiting = 0;
	int m_playerHealth=3;
	float counter = 0;
	float showTime = 0.5f;
	float nshowTime = 0.5f;
	float blink = 0.9f;

	bool isPaused = false;
	bool start = false;
	bool damaged = false;
	bool isRestart = false;

public:

	void run();

	void SpawnPlayer();
	void spawnBullet(std::shared_ptr<Entity> entity, const Vec2& target);
	void spawnSmallEnemy(std::shared_ptr<Entity> enemy);
	void bulletDespawn();
	void GameOver();
	void Start();
	void damage(std::shared_ptr<Entity> entity);
	void damagedUpdate();
	void addHealth(std::shared_ptr<Entity> entity);

	void sRender();

	void sEnemySpawner(float sec);

	void sMovement();

	void sUserInput();

	void sCollision();

	void dtUpdate();
};
