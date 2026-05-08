#pragma once
#include "glm/glm.hpp"

#include <vector> 
#include <string>
#include <memory>


class Skybox {
public:
    Skybox(std::vector<std::string> faces);
    Skybox(uint64_t id);
	~Skybox();
	
	bool getActive() const { return active_; }
	void setActive(bool active) { active_ = active; }
	unsigned int getIdTexture() const { return textureID_; }
	Skybox(const Skybox&) ;
	Skybox& operator=(const Skybox&) ;
	Skybox(Skybox&& other) {
		std::swap(textureID_, other.textureID_);
		std::swap(skyboxVAO, other.skyboxVAO);
		std::swap(skyboxVBO, other.skyboxVBO);
		std::swap(active_, other.active_);
	}
	Skybox& operator=(Skybox&& other) {
		if (this != &other)
		{
			textureID_ = other.textureID_;
			skyboxVAO = other.skyboxVAO;
			skyboxVBO = other.skyboxVBO;
			active_ = other.active_;
		}
		return *this;
	}
	Skybox();
	void Draw();
private:
    unsigned int textureID_;
	unsigned int skyboxVAO, skyboxVBO;
	bool active_ = true;

};
