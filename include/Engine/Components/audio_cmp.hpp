#pragma once 
#include <AL/al.h>
#include <vector>

enum class KSoundType
{
	Audio_2D = 0,
	Audio_3D
};

enum class kSoundState
{
	bShouldStop = 0,
	bSouldPlay,
	bSouldPause,
	bPlay,
	bPause,
	bStop

};

struct audio_component
{
	ALuint p_Source;
	KSoundType sound_type;
	float pitch_ = 1.f;
	float gain_ = 1.f;
	float source_position[3] = { 0.0f,0.0f,0.0f };
	float velocity_[3] = { 0,0,0 };
	bool loop_sound_ = false;
	ALuint buffer_ = 0;
	float listener_position_[3] = { 0,0,0 };
	ALint state = AL_INITIAL;
	size_t source_parent_id = 0;
	size_t listener_parent_id = 0;
	bool calc_fft = false;
	std::vector<short> audiobuffer;
	std::vector<float> fftbuffer;
	int sampleRate = 0;

	audio_component() = default;


	audio_component(audio_component&& other) noexcept {
		std::swap(p_Source, other.p_Source);
		std::swap(sound_type, other.sound_type);
		std::swap(pitch_, other.pitch_);
		std::swap(gain_, other.gain_);
		std::swap(source_position, other.source_position);
		std::swap(velocity_, other.velocity_);
		std::swap(loop_sound_, other.loop_sound_);
		std::swap(buffer_, other.buffer_);
		std::swap(listener_position_, other.listener_position_);
		std::swap(source_parent_id, other.source_parent_id);
		std::swap(listener_parent_id, other.listener_parent_id);
		std::swap(calc_fft, other.calc_fft);
		std::swap(audiobuffer, other.audiobuffer);
		std::swap(sampleRate, other.sampleRate);
		std::swap(fftbuffer, other.fftbuffer);

	}

	audio_component& operator=(audio_component&& other) noexcept {
		if (this != &other)
		{
			p_Source = other.p_Source;
			sound_type = other.sound_type;
			pitch_ = other.pitch_;
			gain_ = other.gain_;
			source_position[0] = other.source_position[0];	
			source_position[1] = other.source_position[1];
			source_position[2] = other.source_position[2];
			velocity_[0] = other.velocity_[0];
			velocity_[1] = other.velocity_[1];
			velocity_[2] = other.velocity_[2];
			loop_sound_ = other.loop_sound_;
			buffer_ = other.buffer_;
			listener_position_[0] = other.listener_position_[0];
			listener_position_[1] = other.listener_position_[1];
			listener_position_[2] = other.listener_position_[2];
			source_parent_id = other.source_parent_id;
			listener_parent_id = other.listener_parent_id;
			calc_fft = other.calc_fft;
			audiobuffer = other.audiobuffer;
			sampleRate = other.sampleRate;
			fftbuffer = other.fftbuffer;

		}
		return *this;
	}
};