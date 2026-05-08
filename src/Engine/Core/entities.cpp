
#include "Core/entities.hpp"
#include <optional>
#include <vector>



size_t ComponentManager::new_entity(bool IsSceneObject,std::string objectname, KObjectType type) {
	size_t size = 1;
	if (!entitiesFree.empty()) {
		size = entitiesFree.front();
		entitiesFree.pop_front();

	}
	else
	{
		for (auto& [key, value] : component_classes_) {

			size = value->size();
			value->grow();
		}
	}
	if(IsSceneObject)
	{
		scene_object_cmp so;
		so.id = size;
		so.name = objectname;
		so.type = type;
		set_component(size, so);
	}
	return size;
}

void ComponentManager::clearAll(size_t e) {

	for (auto& [key, value] : component_classes_) {
		
		value->clear(e);
	}
	entitiesFree.push_back(e);
}