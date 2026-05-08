#include "Input/input.hpp"

#include <execution>

#include "Managment/log.hpp"


Input::Input(GLFWwindow *window)
{
    window_ = window;  
}

Input::~Input()
{
    
}


bool Input::KeyIsDown(const std::string& name)
{

    bool active = false;
    
    if(action_map_.find(name) != action_map_.end()){
        if(action_map_[name] == ActionState::down){
            active = true;
        }
       
    } 
    else{
        KM_ERROR("[Error] Key ({}) don`t found in KeyIsDown ", name);
    }
    return active;
}

bool Input::KeyIsPressed(const std::string& name)
{

    bool active = false;

    if (action_map_.find(name) != action_map_.end()) {
        if (action_map_[name] == ActionState::pressed) {
            active = true;
        }

    }
    else {
        KM_ERROR("[Error] Key ({}) don`t found in KeyIsPressed ", name)

    }
    return active;
}

bool Input::KeyIsReleased(const std::string& name)
{

    bool active = false;

    if (action_map_.find(name) != action_map_.end()) {
        if (action_map_[name] == ActionState::released) {
            active = true;
        }

    }
    else {
        KM_ERROR("[Error] Key ({}) don`t found in KeyIsReleased ", name)

    }
    return active;
}


void Input::AddAction(std::string name, PhisicalInput phisical_input)
{
    bool found = false;
    bool action_exist = false;
    for (const auto& pair : logic_map)
    {
        if (pair.first == name)
        {
            found = true;
            action_exist = true;
            KM_INFO("[Info] Action ({}) already exist ", name)

        }
    }
    if (!found)
    {
        logic_map.insert(std::pair<std::string, PhisicalInput>(name, phisical_input));

    }else
    {
        if(action_exist)
            KM_INFO("[Info] key ({}) is in use  ",(int)phisical_input)
    }
}
void Input::EraseAction(std::string name)
{
    bool found = false;
    for (const auto& pair : logic_map)
    {
        if (pair.first == name)
        {
            found = true;
            KM_INFO("[Info] Action ({}) already exist ", name)
        }
    }
    if(found)
    {
        logic_map.erase(name);
        action_map_.erase(name);
    }
    if(!found){
        KM_INFO("[Info] Action ({}) not found ", name);
           
    }
}
void Input::ReturnMousePosition( double* posX, double* PosY)
{

    glfwGetCursorPos(window_, posX, PosY);
}
void Input::ChangeCursorMode(MouseMode mode)
{

    glfwSetInputMode(window_, GLFW_CURSOR, static_cast<int>(mode));
}

void Input::SetMousePosition(float screen_sitex, float screen_sitey)
{

    glfwSetCursorPos(window_, screen_sitex, screen_sitey);
}
void Input::InputUpdate()
{
    for(const auto& pair : logic_map ){
        if(logic_map.contains(pair.first)){
            if(glfwGetKey(window_, static_cast<int>(pair.second)) == GLFW_PRESS || 
                glfwGetMouseButton(window_, static_cast<int>(pair.second)) == GLFW_PRESS){
                if (key_state_[pair.second] == false){
                    key_state_[pair.second] = true;
                    auto action = logic_map[pair.first];
                    action_map_[pair.first] = ActionState::pressed;
                }
                else{
                    action_map_[pair.first] = ActionState::down;
                }
            }
            else{
                
                if (key_state_[pair.second] == true){
                    key_state_[pair.second] = false;
                    action_map_[pair.first] = ActionState::released;

                }else{
                    action_map_[pair.first] = ActionState::up;

                }
            }
        }
    }
}

