#include "Entity.h"

size_t Entity::id() const
{
	return m_id;
}

bool Entity::isActive() const
{
	return m_active;
}

std::string Entity::tag() const
{
	return m_tag;
}