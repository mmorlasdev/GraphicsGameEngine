#pragma once
#include <AL/al.h>
#include "Components/transform_cmp.hpp"
#include "Managment/log.hpp"


class AudioBuffer
{
public:
	AudioBuffer();
	~AudioBuffer();
	int getChannels() const {return n_channel_;};
	ALuint AddAudio(const std::string filename);
	std::vector<short> getAudioBuffer() const { return audiobuffer; }
	int getSampleRate() const { return sample_rate_; }
	int size_;
	ALuint buffer_;


private:
	
	ALuint sample_rate_;
	int format_;
	int n_channel_;
	float bpm_;
	std::vector<short> audiobuffer;
};