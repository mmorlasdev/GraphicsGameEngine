#pragma once
#include<vector>
#include<optional>
#include<cassert>
#include<memory>
#include <string>
#include<tuple>
#include<unordered_map>
#include<typeinfo>

#include "Components/scene_object_cmp.hpp"


struct Position {


	float x_;
	float y_;
};

/**
 * @class component_list_iterator
 * @brief Iterator for iterating over a list of optional components.
 * @tparam T Type of the components.
 */
template<typename T>
struct component_list_iterator
{

public:

	bool isValid() const {
		return current_ != last_ && current_->has_value();
	}
	/**
	* @brief Constructor for component_list_iterator.
	* @param current Iterator pointing to the current position.
	* @param last Iterator pointing to the last position.
	*/
	component_list_iterator(std::vector<std::optional<T>>::iterator current, std::vector<std::optional<T>>::iterator last) : current_(current), last_(last)
	{

	}
	/**
	* @brief Default constructor for component_list_iterator.
	*/
	component_list_iterator() :end_{ true }
	{

	}
	/**
	* @brief Destructor for component_list_iterator.
	*/
	~component_list_iterator()
	{

	}
	/**
	* @brief Overloaded pre-increment operator (++iter).
	* @return Reference to the updated iterator.
	*/
	component_list_iterator<T> operator++()
	{
		do
		{

			if (current_ == last_ - 1)
			{
				end_ = true;
			}
			if (!end_)
			{
				++current_;
			}


		} while (!current_->has_value() && end_ != true);
		return *this;
	}
	/**
	* @brief Equality comparison operator.
	* @param other Another component_list_iterator to compare with.
	* @return True if equal, false otherwise.
	*/
	bool operator==(const component_list_iterator& other) const
	{
		if (end_)  return other.end_;
		if (end_ != other.end_)  return end_;
		else
		{
			return current_ == other.current_ && last_ == other.last_;

		}
	}
	/**
   * @brief Inequality comparison operator.
   * @param other Another component_list_iterator to compare with.
   * @return True if not equal, false otherwise.
   */
	bool operator!=(const component_list_iterator& other) const
	{
		return !operator==(other);
	}
	/**
   * @brief Returns an iterator pointing to the beginning.
   * @return Iterator pointing to the beginning.
   */
	component_list_iterator<T> begin()
	{
		return *this;
	}

	/**
	 * @brief Returns an iterator pointing to the last position.
	 * @return Iterator pointing to the last position.
	 */
	component_list_iterator<T> last()
	{
		return {};
	}
	/**
	* @brief Dereference operator (*) to access the current value.
	* @return Reference to the current value.
	*/
	T& operator*()
	{
		if (current_ != last_ && current_->has_value())
		{
			return current_->value();
		}
		else {
			return last_->value();
		}
	}

private:
	typename std::vector<std::optional<T>>::iterator current_;  ///< Iterator pointing to the current position.
	typename std::vector<std::optional<T>>::iterator last_;     ///< Iterator pointing to the last position.
	bool end_ = false;                                 ///< Flag indicating if the iterator is at the end.
};

struct component_base {
	virtual ~component_base() = default;
	/**
	* @brief Virtual function to grow the component.
	*/
	virtual void grow() = 0;
	/**
	 * @brief Virtual function to get the size of the component.
	 * @return The size of the component.
	 */
	virtual size_t size() = 0;
	/**
	 * @brief Virtual function to clear the component for a specific entity.
	 * @param e The entity ID for which to clear the component.
	 */
	virtual void clear(size_t e) = 0;
};
/**
 * @tparam T Type of elements stored in the component list.
 * @struct component_list
 * @brief Implementation of the component_base interface for a list of optional components.
 */
template<typename T>
struct component_list : component_base {
	/**
	* @brief Virtual function to grow the component list.
	* @see component_base::grow()
	*/
	virtual void grow() {
		components_.emplace_back();
	}
	/**
	 * @brief Virtual function to get the size of the component list.
	 * @return The size of the component list.
	 * @see component_base::size()
	 */
	virtual size_t size() {
		return components_.size();
	}
	/**
	 * @brief Virtual function to clear a component for a specific entity in the list.
	 * @param e The entity ID for which to clear the component.
	 * @see component_base::clear()
	 */
	virtual void clear(size_t e) {
		components_[e] = std::nullopt;
	}

	/**
	 * @brief Get an iterator to traverse the component list.
	 * @return An iterator for the component list.
	 */
	component_list_iterator<T> get_iterator()
	{
		return component_list_iterator<T>(components_.begin()+1,components_.end());
	}
	std::vector < std::optional<T>> components_;

};

struct ComponentManager {

private:
	/**
	 * @brief Map of component classes, indexed by their type ID.
	 */
	std::unordered_map<std::size_t, std::unique_ptr<component_base>> component_classes_;

	/**
	 * @brief List of entity IDs that are currently free for reuse.
	 */
	std::list<size_t> entitiesFree;
public:
	/**
	 * @brief Constructor for ComponentManager.
	 * @details Initializes a new entity.
	 */
	ComponentManager()
	{

	}

	/**
	 * @brief Adds a component class to the manager.
	 * @tparam T Type of the component to be added.
	 */
	template<typename T> void add_component_class() {

		size_t first_comp;
		if (component_classes_.empty()) {
			first_comp = 0;
		}
		else {
			first_comp = component_classes_.begin()->second.get()->size();
		}

		component_classes_.insert(
			{ typeid(T).hash_code(), //only accept a pair
			std::make_unique<component_list<T>>() });
		auto component_created = component_classes_.find(typeid(T).hash_code());
		for (int a = 0; a < first_comp; a++)
		{
			component_created->second.get()->grow();
		}
	}

	/**
	 * @brief Clears all components for a given entity.
	 * @param e The entity ID.
	 */
	void clearAll(size_t e);

	/**
	 * @brief Gets an iterator for traversing a specific component type.
	 * @tparam componentType Type of the component.
	 * @return Iterator for the specified component type.
	 */
	
	template<typename componentType>
	componentType* get_component(size_t e);

	/**
	 * @brief Sets the specified component for a given entity.
	 * @tparam componentType Type of the component.
	 * @param e The entity ID.
	 * @param ct Reference to the component to be set.
	 */
	template<typename componentType>
	void set_component(size_t e, componentType& ct);

	template<typename componentType>
	component_list_iterator<componentType> get_iterator();

	/**
	 * @brief Creates a new entity and returns its ID.
	 * @return The ID of the new entity.
	 */
	size_t new_entity(bool isSceneObject = false,const std::string objectname="",  KObjectType type = KObjectType::none);

};

template<typename componentType>
void ComponentManager::set_component(size_t e, componentType& ct) {
	auto hc = typeid(componentType).hash_code();
	assert(component_classes_.size());
	assert(component_classes_.contains(hc));
	assert(e != 0);
	auto component_list_it = component_classes_.find(hc);
	auto& cl = *static_cast<component_list<componentType>*>(component_list_it->second.get());
	assert(e < cl.size());
	//cl.components_[e] = std::make_optional<componentType>(ct);
	cl.components_[e] = std::move(ct);
}

template<typename componentType>
componentType* ComponentManager::get_component(size_t e) {
	auto hc = typeid(componentType).hash_code();
	assert(component_classes_.size());
	assert(component_classes_.contains(hc));
	assert(e != 0);
	auto component_list_it = component_classes_.find(hc);
	auto& cl = *static_cast<component_list<componentType>*>(component_list_it->second.get());
	assert(e < cl.size());
	auto& component_opt = cl.components_.at(e);
	if (!component_opt.has_value()) return nullptr;

	return &component_opt.value();
}

template<typename componentType>
component_list_iterator<componentType> ComponentManager::get_iterator()
{
	auto hc = typeid(componentType).hash_code();
	assert(component_classes_.size());
	assert(component_classes_.contains(hc));
	auto component_list_it = component_classes_.find(hc);
	auto& cl = *static_cast<component_list<componentType>*>(component_list_it->second.get());
	return cl.get_iterator();
}

