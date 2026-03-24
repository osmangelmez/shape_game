#pragma once
#include "Vec2.h"
#include <SFML/Graphics.hpp>


class CTransform
{
public:
	Vec2 pos = { 0.0f,0.0f };
	Vec2 velocity = { 0.0f,0.0f };
	float angle = 0;

	CTransform(const Vec2& p, const Vec2& v, const float a)
		:pos(p), velocity(v), angle(a)
	{
	}
};

class CShape
{
public:
	sf::CircleShape circle;

	CShape(float radius, int points, const sf::Color& color, const sf::Color& outline, float thickness)
		:circle(radius, points)
	{
		circle.setFillColor(color);
		circle.setOutlineColor(outline);
		circle.setOutlineThickness(thickness);
		circle.setOrigin(radius, radius);
	}
};

class CCollision
{
public:
	float radius = 0;

	CCollision(float r)
		:radius(r) {}
};

class CScore
{
public:
	int score = 0;

	CScore(int s)
		:score(s) {}
};


class CLifespan
{
public:
	float remaining = 0.0f;
	float total = 0.0f;

	CLifespan(float total)
		:remaining(total), total(total) {}

};

class CHealth
{
public:
	int health = 0;

	CHealth(int h)
		:health(h) {}
};

class CInput
{
public:
	bool up = false;
	bool down = false;
	bool right = false;
	bool left = false;

	CInput()
	{
	}
};



























