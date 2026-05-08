#pragma once
#include "Renderer/program.hpp"
#include <string>
#include <memory>

class BasePostProcess
{
public:
	
	virtual void Blind() = 0;
	bool IsActive() const { return active_; }
	std::shared_ptr<Program> GetProgram() { return post_process_prg; }
	void SetActive(bool active) { active_ = active;}

	

protected:
	BasePostProcess() = default;
	std::shared_ptr<Program> post_process_prg;
	bool active_ = true;
};

class DefaultPostProcess : public BasePostProcess
{
public:
	DefaultPostProcess(std::string& rute);
	virtual void Blind();

protected:
	DefaultPostProcess() = default;

};