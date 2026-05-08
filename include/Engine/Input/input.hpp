#pragma once

#include <map>
#include <string>
#include <GLFW/glfw3.h>
#include "Input/phisicalinput.hpp"
class Input
{
    enum class ActionState
    {
        up = 0,
        down,
        pressed,
        released,
    };
public:
    /**
     * @brief Constructor for Input.
     * @param window The GLFW window handle.
     */
    Input(GLFWwindow* window);

    /**
     * @brief Destructor for Input.
     */
    ~Input();

    /**
     * @brief Checks if a key is currently pressed.
     * @param name The name of the key.
     * @return True if the key is pressed, false otherwise.
     */
    bool KeyIsPressed(const std::string& name);

    /**
     * @brief Checks if a key is currently down.
     * @param name The name of the key.
     * @return True if the key is down, false otherwise.
     */
    bool KeyIsDown(const std::string& name);

    /**
     * @brief Checks if a key has been released.
     * @param name The name of the key.
     * @return True if the key has been released, false otherwise.
     */
    bool KeyIsReleased(const std::string& name);

    /**
     * @brief Erases an action from the input system.
     * @param name The name of the action to be erased.
     */
    void EraseAction(std::string name);

    /**
     * @brief Adds an action to the input system.
     * @param name The name of the action.
     * @param input The physical input associated with the action.
     */
    void AddAction(std::string name, PhisicalInput input);

    /**
     * @brief Changes the cursor mode for the mouse.
     * @param mode The new cursor mode.
     */
    void ChangeCursorMode(MouseMode mode);

    /**
     * @brief Returns the current mouse position.
     * @param posX Pointer to store the X-coordinate of the mouse position.
     * @param posY Pointer to store the Y-coordinate of the mouse position.
     */
    void ReturnMousePosition(double* posX, double* posY);


    /**
     * @brief Set the current mouse position to the center of the screen.
     * @param screen_width screen widht.
     * @param screen_height screen height.
     */
    void SetMousePosition(float screen_width, float screen_height);
    /**
     * @brief Checks if a mouse button is currently down.
     * @param name The name of the mouse button.
     * @return True if the mouse button is down, false otherwise.
     */
    bool MouseButtonIsDown(const std::string& name);

    /**
     * @brief Checks if a mouse button has been pressed.
     * @param name The name of the mouse button.
     * @return True if the mouse button has been pressed, false otherwise.
     */
    bool MouseButtonPressed(const std::string& name);

    /**
     * @brief Checks if a mouse button has been released.
     * @param name The name of the mouse button.
     * @return True if the mouse button has been released, false otherwise.
     */
    bool MouseButtonReleased(const std::string& name);

    /**
     * @brief Updates the input system.
     */
    void InputUpdate();

private:
   
    std::map<std::string, PhisicalInput> logic_map; ////< Map linking physical inputs to action names.
    std::map<std::string, ActionState> action_map_; ////< Map linking action names to their current state.
    std::map<PhisicalInput, bool> key_state_; ////< Map storing the current state of keys.
    int released_count_error_; ////< Error count for released actions.
    int pressed_count_error_; ////< Error count for pressed actions.
    int down_count_error_; ////< Error count for down actions.
    GLFWwindow* window_; ////< The GLFW window handle.
};


