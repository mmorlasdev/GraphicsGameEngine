#include "Systems/Audio/audio_buffer.hpp"
#include <vorbis/vorbisfile.h>
#include "stb_vorbis.c"
#include "Components/transform_cmp.hpp"
#include "Managment/log.hpp"
#include "soundtouch/BPMDetect.h"
AudioBuffer::AudioBuffer()
{
	size_ = 0;
	sample_rate_ = 0;
	format_ = 0;
	n_channel_ = 0;
	buffer_ = 0;
}
ALuint AudioBuffer::AddAudio(const std::string filename)
{
	
	FILE* soundFile = NULL;
	OggVorbis_File vorbisFile;
	vorbis_info* vorbisInfo;

	fopen_s(&soundFile, filename.c_str(), "rb");
	if (!soundFile)
		return false;

	// Open the OGG file
	if (ov_open_callbacks(soundFile, &vorbisFile, NULL, 0, OV_CALLBACKS_DEFAULT) < 0) {
		fclose(soundFile);
		return false;
	}

	// Get the vorbis file information
	vorbisInfo = ov_info(&vorbisFile, -1);

	// Set the OpenAL format based on the number of channels and bits per sample
	if (vorbisInfo->channels == 1)
		format_ = (vorbisInfo->bitrate_upper == 8) ? AL_FORMAT_MONO8 : AL_FORMAT_MONO16;
	else if (vorbisInfo->channels == 2)
		format_ = (vorbisInfo->bitrate_upper == 8) ? AL_FORMAT_STEREO8 : AL_FORMAT_STEREO16;
	else {
		// Handle other channel configurations if necessary
		ov_clear(&vorbisFile);
		fclose(soundFile);
		return false;
	}


	fclose(soundFile);
	// Read the OGG data and convert it to PCM
	const int bufferSize = 4096;

	int16_t* output;
	int samples_rate = vorbisInfo->rate;
	int samples_count = stb_vorbis_decode_filename(filename.c_str(), &vorbisInfo->channels, &samples_rate, &output);

	if (samples_count < 0) {
		// Error al abrir el archivo OGG
		free(output);
		ov_clear(&vorbisFile);
		fclose(soundFile);
		return false;
	}

	audiobuffer.assign(output, output + samples_count * vorbisInfo->channels);
	std::vector<short> samples(output, output + samples_count * vorbisInfo->channels);

	soundtouch::BPMDetect bmp(vorbisInfo->channels, vorbisInfo->rate);
	std::vector<soundtouch::SAMPLETYPE> floatSamples(samples.size());

	for (size_t i = 0; i < samples.size(); ++i) {
		floatSamples[i] = static_cast<soundtouch::SAMPLETYPE>(samples[i]) / 32768.0f; 
		
	}
	//bmp.inputSamples(floatSamples.data(), floatSamples.size());
//	bpm_ = bmp.getBpm();
	// Create OpenAL buffer and load the PCM data
	sample_rate_ = vorbisInfo->rate;
	buffer_ = 0;
	alGenBuffers(1, &buffer_);
	alBufferData(buffer_, format_, samples.data(), samples_count * sizeof(short), sample_rate_);
	ov_clear(&vorbisFile);
	free(output);
	return buffer_;
}

AudioBuffer::~AudioBuffer()
{
	

}
