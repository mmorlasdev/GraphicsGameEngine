#pragma once

#include <AL/al.h>
#include <AL/alc.h>
#include <glm/vec3.hpp>
#include "Components/audio_cmp.hpp"
#include "Core/engine.hpp"
#include <Systems/Audio/audio_source.hpp>


class AudioDevice {
private:
	AudioDevice();
	~AudioDevice();
public:
	static AudioDevice& get();
private:
	ALCdevice* ALCdevice_;
	ALCcontext* ALCcontext_;
};

class AudioSystem
{
	
public:

	AudioSystem(Engine *engine);
	~AudioSystem();
	void PlayWithCrossfade(AudioSource& audio,ALuint buffer ,float fade_time);
	void Update();
	void calculateFFTAtTime(const std::vector<short>& audioBuffer, int sampleRate, double timeElapsed, int windowSize,std::vector<float>& fftbuffer);

private:

	Engine *engine_;
	std::thread *thread;
private:
	void CrossFading(AudioSource* audio, AudioSource* audio2, float fade_time);
};



