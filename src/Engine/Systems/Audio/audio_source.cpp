#include "Systems/Audio/audio_source.hpp"
#include <AL/al.h>
#include "Managment/log.hpp"
#include <Components/camera_cmp.hpp>

#include "Components/audio_cmp.hpp"

AudioSource::AudioSource(Engine* engine)
{
	engine_ = engine;
	audio_component tmp_audio_cmp;
	entity_id = engine->GetComponentManager()->new_entity();
	tmp_audio_cmp.listener_parent_id = engine->GetMainCamera();
	engine->GetComponentManager()->set_component<audio_component>(entity_id, tmp_audio_cmp);
	auto audio = engine->GetComponentManager()->get_component<audio_component>(entity_id);

	alGenSources(1, &audio ->p_Source);
	alSourcef(audio->p_Source, AL_PITCH, audio->pitch_);
	alSourcef(audio->p_Source, AL_GAIN, audio->gain_);
	alSource3f(audio->p_Source, AL_POSITION, audio->source_position[0], audio->source_position[1], audio->source_position[2]);
	alSource3f(audio->p_Source, AL_VELOCITY, audio->velocity_[0], audio->velocity_[1], audio->velocity_[2]);
	alSourcei(audio->p_Source, AL_LOOPING, audio->loop_sound_);
	alSourcei(audio->p_Source, AL_BUFFER, audio->buffer_);
	alListener3f(AL_POSITION, 0, 0, 0);
}
AudioSource::AudioSource(Engine* engine, size_t source_parent, size_t listener_parent)
{
	engine_ = engine;
	audio_component tmp_audio_cmp;

	tmp_audio_cmp.listener_parent_id = listener_parent;
	tmp_audio_cmp.source_parent_id = source_parent;
	auto entity_id = engine->GetComponentManager()->new_entity();
	engine->GetComponentManager()->set_component<audio_component>(entity_id, tmp_audio_cmp);
	auto audio = engine->GetComponentManager()->get_component<audio_component>(entity_id);

	alGenSources(1, &audio->p_Source);
	alSourcef(audio->p_Source, AL_PITCH, audio->pitch_);
	alSourcef(audio->p_Source, AL_GAIN, audio->gain_);
	alSource3f(audio->p_Source, AL_POSITION, audio->source_position[0], audio->source_position[1], audio->source_position[2]);
	alSource3f(audio->p_Source, AL_VELOCITY, audio->velocity_[0], audio->velocity_[1], audio->velocity_[2]);
	alSourcei(audio->p_Source, AL_LOOPING, audio->loop_sound_);
	alSourcei(audio->p_Source, AL_BUFFER, audio->buffer_);
	alListener3f(AL_POSITION, 0, 0, 0);
}
AudioSource::~AudioSource()
{
	

}

void AudioSource::Audio2D(const ALuint buffer_to_play)
{
	if (buffer_to_play != 0) {
		auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
		audio->sound_type = KSoundType::Audio_2D;
	
		if (buffer_to_play != audio->buffer_)
		{
			audio->buffer_ = buffer_to_play;
			Stop();
			alSourcei(audio->p_Source, AL_BUFFER, (ALint)audio->buffer_);
		}

		alSourcePlay(audio->p_Source);

		audio->state = AL_PLAYING;
		std::cout << "playing sound\n";
	}
	

}
void AudioSource::Audio3D(const ALuint buffer_to_play)
{

	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->sound_type = KSoundType::Audio_3D;

	if (buffer_to_play != audio->buffer_)
	{
		audio->buffer_ = buffer_to_play;
		alSourcei(audio->p_Source, AL_BUFFER, (ALint)audio->buffer_);
	}
	alDistanceModel(AL_LINEAR_DISTANCE_CLAMPED);
	alSourcef(audio->p_Source, AL_REFERENCE_DISTANCE, reference_distance);
	alSourcef(audio->p_Source, AL_MAX_DISTANCE, max_distance);
	alSourcef(audio->p_Source, AL_ROLLOFF_FACTOR, rolloff_factor);
	alSourcePlay(audio->p_Source);
	audio->state = AL_PLAYING;

}

void AudioSource::PlayAudio2D(const ALuint &buffer_to_play)
{
	Audio2D(buffer_to_play);
}
void AudioSource::PlayAudio3D(const ALuint& buffer_to_play)
{
	Audio3D(buffer_to_play);
}
void AudioSource::Pause()
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->state = AL_PAUSED;
	alSourcePause(audio->p_Source);
}
void AudioSource::ContinuePlaying()
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->state = AL_PLAYING;
	alSourcePlay(audio->p_Source);
}
void AudioSource::activeFFT(bool active, std::vector<short> audiobuffer, int sampleRate)
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->calc_fft = active;
	audio->audiobuffer = audiobuffer;
	audio->sampleRate = sampleRate;	
}
void AudioSource::setListenerPosition(float position[3])
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->listener_position_[0] = position[0];
	audio->listener_position_[1] = position[1];
	audio->listener_position_[2] = position[2];
	audio->listener_parent_id = 0;
	alListener3f(AL_VELOCITY, 0, 0, 0);
}
void AudioSource::setSourcePosition(float position[3])
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);

	audio->source_position[0] = position[0];
	audio->source_position[1] = position[1];
	audio->source_position[2] = position[2];
	audio->source_parent_id = 0;
}
void AudioSource::setVelocity(float velocity[3])
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->velocity_[0] = velocity[0];
	audio->velocity_[1] = velocity[1];
	audio->velocity_[2] = velocity[2];
	alSource3f(audio->p_Source, AL_VELOCITY, audio->velocity_[0], audio->velocity_[1], audio->velocity_[2]);
}
void AudioSource::setPitch(float pitch)
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->pitch_ = pitch;
	alSourcef(audio->p_Source, AL_PITCH, audio->pitch_);
}
void AudioSource::setGain(float gain)
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->gain_ = gain;
	alSourcef(audio->p_Source, AL_GAIN, audio->gain_);
}
void AudioSource::setSourceParent(size_t parent)
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->source_parent_id = parent;
}
void AudioSource::setListenerParent(size_t parent)
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->listener_parent_id = parent;
}
void AudioSource::setLoopSound(bool loop)
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->loop_sound_ = loop;
	alSourcei(audio->p_Source, AL_LOOPING, audio->loop_sound_);
}
void AudioSource::Stop()
{
	auto audio = engine_->GetComponentManager()->get_component<audio_component>(entity_id);
	audio->state = AL_STOPPED;
	alSourceStop(audio->p_Source);
}

