#pragma once
#include <string>

enum class KObjectType
{
	none,
	parent,
	child,
	
};
struct scene_object_cmp
{
	size_t id;
	std::string name;
	KObjectType type;
	bool active = true;
};

