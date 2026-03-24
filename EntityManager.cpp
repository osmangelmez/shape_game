#include <memory>
#include "EntityManager.h"

std::shared_ptr<Entity> EntityManager::addEntity(std::string tag)
{
	std::shared_ptr<Entity> entity = std::make_shared<Entity>(tag, m_totalEntities++);
	m_toAdd.push_back(entity);
	return entity;
}

void EntityManager::update()
{
	for (std::shared_ptr<Entity> entity : m_toAdd)
	{
		m_entities.push_back(entity);
		m_entityMap[entity->tag()].push_back(entity);
	}
	m_toAdd.clear();
	for (std::shared_ptr<Entity> entity : m_entities)
	{
		if (!entity->isActive())
		{
			m_toRemove.push_back(entity);
		}
	}
	for (std::shared_ptr<Entity> entity : m_toRemove)
	{
		m_entities.erase(std::remove(m_entities.begin(), m_entities.end(), entity), m_entities.end());
		m_entityMap[entity->tag()].erase(std::remove(m_entityMap[entity->tag()].begin(), m_entityMap[entity->tag()].end(), entity), m_entityMap[entity->tag()].end());
	}
	m_toRemove.clear();
}

EntityVec& EntityManager::getAllEntities()
{
	return m_entities;
}

EntityVec& EntityManager::getEntities(std::string tag) 
{
	return m_entityMap[tag];
}
