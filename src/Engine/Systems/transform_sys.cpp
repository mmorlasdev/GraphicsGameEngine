#include "Systems/transform_sys.h"
#include <glm/gtx/quaternion.hpp>
void TransformSystem(Engine *engine) {

    auto iterator = engine->GetComponentManager()->get_iterator<transform_component>();
    float to_rad = glm::pi<float>()/180.0f;

    for (auto it = iterator.begin(); it != iterator.last(); ++it) {
        if(it.isValid())
        {
            auto position = (*it).position;
            auto scale = (*it).scale;
            glm::mat4 model = glm::identity<glm::mat4>();
            if (!(*it).usePhysics) {
                
                glm::vec3 worldPos = { 0.0f,0.0f,0.0f };
                

                auto parent = (*it).parent_id;
                if (parent != 0)
                {
                    auto parent = engine->GetComponentManager()->get_component<transform_component>((*it).parent_id);
                    model = model * parent->modelParent;
                    worldPos += parent->worldposition;
                }
                worldPos += (*it).position;
                (*it).worldposition = worldPos;

                auto rotation = (*it).rotation;

                model = glm::translate(model, position);
                model = glm::rotate(model, rotation.x * to_rad, glm::vec3(1.0f, 0.0f, 0.0f));
                model = glm::rotate(model, rotation.y * to_rad, glm::vec3(0.0f, 1.0f, 0.0f));
                model = glm::rotate(model, rotation.z * to_rad, glm::vec3(0.0f, 0.0f, 1.0f));
                model = glm::scale(model, scale);
                (*it).modelParent = model;
            }
            else {



                glm::quat rotation_quad((*it).rotationPhysics.x, (*it).rotationPhysics.y,
                    (*it).rotationPhysics.z, (*it).rotationPhysics.w);
                glm::mat4 rotation = glm::mat4_cast(rotation_quad);
                model = glm::translate(model, (*it).worldposition);
                model = model * rotation;
                model = glm::scale(model, scale);
                (*it).modelParent = model;
            }
        }
    }
}
