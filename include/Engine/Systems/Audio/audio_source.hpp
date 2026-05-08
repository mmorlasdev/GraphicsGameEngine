#pragma once
#include "Systems/Audio/audio_source.hpp"
#include <vorbis/vorbisfile.h>
#include <AL/al.h>

#include "Components/transform_cmp.hpp"
#include "Core/engine.hpp"
#include "Managment/log.hpp"

class AudioSource
{
private:
	void Audio2D(const ALuint buffer_to_play = 0);
	void Audio3D(const ALuint buffer_to_play = 0);

public:
	AudioSource(Engine *engine);
	AudioSource(Engine* engine,size_t source_parent_id, size_t listener_parent_id);
	~AudioSource();

	void PlayAudio2D(const ALuint& buffer_to_play);
	void PlayAudio3D(const ALuint& buffer_to_play);

	void setListenerPosition(float position[3]);
	void setSourcePosition(float position[3]);
	void setVelocity(float velocity[3]);
	void setPitch(float pitch);
	void setGain(float gain);
	void setSourceParent(size_t parent);
	void setListenerParent(size_t parent) ;
	size_t getEntity() { return entity_id; }
	void setLoopSound(bool loop);
	void Pause();
	void Stop();
	void ContinuePlaying();
	void activeFFT(bool active, std::vector<short> audiobuffer, int sampleRate);

	float reference_distance = 20.0f;
	float max_distance = 200.0f;
	float rolloff_factor = 1.0f;
private:
	Engine* engine_;
	size_t entity_id = 0;
};