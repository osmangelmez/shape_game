#pragma once
#include "Entity.h"
#include <vector>
#include <iostream>

typedef std::vector<std::shared_ptr<Entity>> EntityVec;
typedef std::map<std::string, EntityVec> EntityMap;

class EntityManager
{
	EntityVec m_entities;
	EntityMap m_entityMap;
	EntityVec m_toAdd;
	EntityVec m_toRemove;

	size_t m_totalEntities = 0;

public:

	std::shared_ptr<Entity> addEntity(std::string tag);
	void update();
	EntityVec& getAllEntities();
	EntityVec& getEntities(std::string tag);
	
};
