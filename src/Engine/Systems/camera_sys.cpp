#include "Systems/camera_sys.h"
#include "Renderer/program.hpp"
#include "Components/camera_cmp.hpp"
#include "Components/transform_cmp.hpp"


CameraSystem::CameraSystem(Engine* engine)
{
	engine_ = engine;

    if (!camera_input_initialized) {
        engine_->GetMainWindow()->input.AddAction("Camera_Forward", PhisicalInput::W);
        engine_->GetMainWindow()->input.AddAction("Camera_Backward", PhisicalInput::S);
        engine_->GetMainWindow()->input.AddAction("Camera_Left", PhisicalInput::A);
        engine_->GetMainWindow()->input.AddAction("Camera_Right", PhisicalInput::D);
        engine_->GetMainWindow()->input.AddAction("RightClick", PhisicalInput::MouseButtonRight);
        camera_input_initialized = true;
    }
}

CameraSystem::~CameraSystem()
{
    
}

size_t CameraSystem::CreateCamera(glm::vec3 position , float FOVdeg, float NearPlane, float FarPlane){

    camera_component tmp_camera_cmp;
    transform_component transform;
    transform.position = position;
	tmp_camera_cmp.FOVdeg = FOVdeg;
	tmp_camera_cmp.nearPlane = NearPlane;
	tmp_camera_cmp.farPlane = FarPlane;
    tmp_camera_cmp.Wwidth = engine_->GetMainWindow()->GetWith();
    tmp_camera_cmp.Wheight = engine_->GetMainWindow()->GetHeight();
    tmp_camera_cmp.LastWwidth = engine_->GetMainWindow()->GetWith();
    tmp_camera_cmp.LastWheight = engine_->GetMainWindow()->GetHeight();
    size_t entity = 0;

    if(camera_counter>0)
    {
        std::string name = "Camera " + std::to_string(camera_counter);
	    tmp_camera_cmp.isActivated_ = false;
		tmp_camera_cmp.can_move = false;
        entity = engine_->GetComponentManager()->new_entity(true, name);
    }
    else
    {
        tmp_camera_cmp.isActivated_ = true;
        entity = engine_->GetComponentManager()->new_entity();
        engine_->SetMainCamera(entity);
		tmp_camera_cmp.can_move = true;
      
    }
    camera_counter++;
    tmp_camera_cmp.id_ = entity;
	
    engine_->GetComponentManager()->set_component<camera_component>(entity, tmp_camera_cmp);
    engine_->GetComponentManager()->set_component<transform_component>(entity, transform);


    return entity;
}

void CameraSystem::UpdateCamera()
{
    auto iterator = engine_->GetComponentManager()->get_iterator<camera_component>();
    for (auto it = iterator.begin(); it != iterator.last(); ++it) {
        if (it.isValid() && (*it).isActivated_)
        {
            auto transform = engine_->GetComponentManager()->get_component<transform_component>((*it).id_);

            auto pos = transform->position;
            auto ori = (*it).Orientation;
            auto view = glm::lookAt(pos,pos + ori,(*it).Up);
            (*it).view_ = view;

            auto fov = (*it).FOVdeg;

            auto wh = (float)(*it).Wheight;

            if (wh <= 0) {
                wh = 2.0f;
            }

            auto aspect = (float)(*it).Wwidth / (float)(*it).Wheight;

            auto near = (*it).nearPlane;
            auto far = (*it).farPlane;

            if (far == 0) {
                far = 1000;
            }

            auto proj = glm::perspective(glm::radians(fov), aspect, near, far);

            (*it).projection_ = proj;

              if (!(*it).can_move)
              {
                 glm::vec3 front;
                front.x = cos(glm::radians(transform->rotation.x)) * cos(glm::radians(transform->rotation.y));
                front.y = sin(glm::radians(transform->rotation.y));
                front.z = sin(glm::radians(transform->rotation.x)) * cos(glm::radians(transform->rotation.y));
                (*it).Orientation = glm::normalize(front);
                // also re-calculate the Right and Up vector
                glm::vec3 Right = glm::normalize(glm::cross((*it).Orientation, {0.0f,1.0f,0.0f}));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
                if (transform->rotation.z != 0.0f) {
                    glm::quat rollQuat = glm::angleAxis(glm::radians(transform->rotation.z), (*it).Orientation);
                    (*it).Up = glm::rotate(rollQuat, (*it).Up);
                    Right = glm::rotate(rollQuat, Right);

                }
                (*it).Up = glm::normalize(glm::cross(Right, (*it).Orientation));

              }  
          
            
        }
    }
}

void CameraSystem::UpdateCameraPosition() {
    auto camera = engine_->GetComponentManager()->get_component<camera_component>(engine_->GetMainCamera());

    auto transform = engine_->GetComponentManager()->get_component<transform_component>(engine_->GetMainCamera());
	if (camera->isActivated_ && camera->can_move)
	{
	   

	    if (engine_->GetMainWindow()->input.KeyIsDown("Camera_Forward"))
	    {
            transform->position += camera->speed * camera->Orientation;
	    }

	    if (engine_->GetMainWindow()->input.KeyIsDown("Camera_Backward"))
	    {
            transform->position += camera->speed * -(camera->Orientation);
	    }

	    if (engine_->GetMainWindow()->input.KeyIsDown("Camera_Left"))
	    {
            transform->position += camera->speed * -glm::normalize(glm::cross(camera->Orientation, camera->Up));
	    }

	    if (engine_->GetMainWindow()->input.KeyIsDown("Camera_Right"))
	    {
            transform->position += camera->speed * glm::normalize(glm::cross(camera->Orientation, camera->Up));
	    }

	    if (engine_->GetMainWindow()->input.KeyIsDown("RightClick")) {

	        if (camera->firstClick_) {

	            engine_->GetMainWindow()->input.SetMousePosition((float)engine_->GetMainWindow()->GetWith() / 2.0f, (float)engine_->GetMainWindow()->GetHeight() / 2.0f);
	            camera->firstClick_ = false;
	        }

	        double mouseX;
	        double mouseY;
	        engine_->GetMainWindow()->input.ChangeCursorMode(MouseMode::Hidden);

	        engine_->GetMainWindow()->input.ReturnMousePosition(&mouseX, &mouseY);

	        // Normalizes and shifts the coordinates of the cursor such that they begin in the middle of the screen
	        // and then "transforms" them into degrees 
            transform->rotation.x = sensitivity_ * (float)(mouseY - (static_cast<float>(engine_->GetMainWindow()->GetHeight()) / 2.0f)) /
                static_cast<float>(engine_->GetMainWindow()->GetHeight())
	            ;
            transform->rotation.y = sensitivity_ * (float)(mouseX - (static_cast<float>(engine_->GetMainWindow()->GetWith()) / 2)) /
                static_cast<float>(engine_->GetMainWindow()->GetWith());
            camera->LastOrientation = transform->rotation;

	        // Calculates upcoming vertical change in the Orientation
	        glm::vec3 newOrientation = glm::rotate(camera->Orientation, glm::radians(-transform->rotation.x),
                glm::normalize(glm::cross(camera->Orientation, camera->Up)));


	        // Decides whether or not the next vertical Orientation is legal or not
	        if (abs(glm::angle(newOrientation, camera->Up) - glm::radians(90.0f)) <= glm::radians(85.0f))
	        {
	            camera->Orientation = newOrientation;
	        }

	        // Rotates the Orientation left and right
	        camera->Orientation = glm::rotate(camera->Orientation, glm::radians(-transform->rotation.y), camera->Up);

	        // Sets mouse cursor to the middle of the screen so that it doesn't end up roaming around
	        glfwSetCursorPos(engine_->GetMainWindow()->window_, static_cast<float>((engine_->GetMainWindow()->GetWith()) / 2.0f), static_cast<float>((engine_->GetMainWindow()->GetHeight()) / 2.0f));

	    }
	    else if (engine_->GetMainWindow()->input.KeyIsReleased("RightClick"))
	    {
	        engine_->GetMainWindow()->input.ChangeCursorMode(MouseMode::Visible);
	        camera->firstClick_ = true;
	    }
    }

}

void CameraSystem::CameraCanMove(size_t entity, const bool can_move)
{

    engine_->GetComponentManager()->get_component<camera_component>(entity)->can_move = can_move;
	
}

void CameraSystem::ChangeSensivity(const float sensitivity)
{
	this->sensitivity_ = sensitivity;
}

void CameraSystem::LookAt(size_t entity, glm::vec3 target)
{
    auto camera = engine_->GetComponentManager()->get_component<camera_component>(entity);
    auto transformCamera = engine_->GetComponentManager()->get_component<transform_component>(entity);
    auto view = glm::lookAt(transformCamera->position,
         target ,
        camera->Up);

    camera->view_ = view;
}