#pragma once

#include <iostream>
#include <optional>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Input/input.hpp"


class Engine;
class Window {

public:
    /**
	 * @brief Creates a window with the specified parameters.
	 * @param engine A pointer to the Engine instance.
	 * @param w Width of the window.
	 * @param h Height of the window.
	 * @param title Title of the window.
	 * @return An optional Window instance (std::nullopt if creation fails).
	 */
    static std::optional <Window> make(int w, int h, const char* title, Engine* engine);
    /**
   * @brief Checks if the window is done (should be closed).
   * @return True if the window is done, false otherwise.
   */
    bool is_done() const;

    /**
     * @brief Updates the window.
     */
    void Update();
    /**
	 * @brief Destructor for the Window class.
	 */
    ~Window();
    /**
	 * @brief Deleted copy constructor for the Window class.
	 */
    Window(const Window&) = delete;
	    /**
	 * @brief Move constructor for the Window class.
	 */
    Window(Window&);
    /**
	 * @brief Gets the time elapsed between the current frame and the last frame.
	 * @return The delta time.
	 */
    double GetDeltaTime();
    /**
	 * @brief Renders the window.
	 */
    void Render();
    /**
    * @brief Gets the time elapsed between the current frame and the last frame.
    * @return The current Frame.
    */
   // double get_current_frame();
    int GetWith();
    int GetHeight();
    
	void set_limit_fps(float fps) { target_fps_ = fps;
	target_frame_duration_ = 1.0f / target_fps_;
	 limit_fps_ = true;
    }
private:
    /**
    * @brief Private constructor for the Window class.
    * @param w The GLFW window handle.
    */
    Window(GLFWwindow* w, Engine* engine);
    void CalculateDeltaTime();
public:
    Input input;                          ///< Input manager for the window.
    GLFWwindow* window_;                  ///<   Gets the GLFW window handle.
    
private:
   // VisualInterface visual_interface_;    ///< Flag The visual interface for the window.
    double currente_frame_;               ///< Flag Time of the current frame.
    double last_frame_;                   ///< Flag Time of the last frame.
    double delta_time_;                   ///< Time elapsed between the current frame and the last frame.
    int width_;
    int height_;
    bool imgui_created_ = false;
    Engine* engine_;
    double target_fps_;
    double target_frame_duration_;
	bool limit_fps_ = false;
};


