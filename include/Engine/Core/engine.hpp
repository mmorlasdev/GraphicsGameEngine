/**
 * @file Engine.h
 * @brief Header file for the Engine class.
 */

#pragma once

#include "threads.hpp"
#include "Managment/LogManager.hpp"
#include "Core/entities.hpp"
#include "Renderer/frame_buffer.hpp"
#include "Core/window.hpp"



/**
  * @class Engine
  * @brief The main class representing the game engine.
  */

class Engine
{
public:
    /**
     * @brief Constructor for the Engine class.
     * @param resizable Flag indicating whether the engine window is resizable.
     */
    Engine(bool resizable = false, int w = 2040, int h = 1024, std::string name = "KM_Graphics");

    /**
     * @brief Destructor for the Engine class.
     */
    ~Engine();

    std::shared_ptr <ComponentManager> GetComponentManager();
    std::shared_ptr <FrameBuffer> getSceneBuffer();
    std::shared_ptr <FrameBuffer> getGameBuffer();
    void ActiveGameScene(size_t camera);
    std::shared_ptr <Window> GetMainWindow();
    void SetMainCamera(size_t camera);
    size_t GetMainCamera();
    size_t GetGameCamera();

    bool isInit();
    bool isDone();
    int blinn = false;
    bool imgui_init = false;

    
private:

    std::shared_ptr<Window> mWindow_;
    bool is_init;
    JobsSystem job_;
    LogManager core_log_; ///< The LogManager instance for handling engine logs.
    std::shared_ptr <ComponentManager> component_manager;
    std::shared_ptr<FrameBuffer> mSceneBuffer_;
    std::shared_ptr<FrameBuffer> mGameBuffer_;
    size_t mScene_;
    size_t mGame_ = 0;


};
