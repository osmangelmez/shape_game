#pragma once
#include <memory>
#include "Component.h"
class Entity
{
	friend class EntityManager;
	size_t m_id = 0;
	std::string m_tag = "default";
	bool m_active = true;

public:
	std::shared_ptr<CTransform> cTransform;
	std::shared_ptr<CShape> cShape;
	std::shared_ptr<CCollision> cCollision;
	std::shared_ptr<CInput> cInput;
	std::shared_ptr<CScore> cScore;
	std::shared_ptr<CLifespan> cLifSpan;
	std::shared_ptr<CHealth> cHealth;

	Entity(){}
	Entity(std::string tag, int id)
		:m_tag(tag),m_id(id) {}

	bool isActive() const;
	size_t id() const;
	std::string tag() const;
	void destroy() { m_active = false; }


};
