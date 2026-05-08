#include "Systems/Audio/audio_sys.hpp"
#include <vorbis/vorbisfile.h>
#include <AL/al.h>
#include <fftw3.h>
#include "Components/transform_cmp.hpp"
#include "Managment/log.hpp"


AudioDevice& AudioDevice::get() {

	static AudioDevice snd_device;
	return snd_device;
}
AudioDevice::AudioDevice()
{
	ALCdevice_ = alcOpenDevice(nullptr); // nullptr = get default device
	if (!ALCdevice_)
		throw("failed to get sound device");

	ALCcontext_ = alcCreateContext(ALCdevice_, nullptr);  // create context
	if (!ALCcontext_)
		throw("Failed to set sound context");

	if (!alcMakeContextCurrent(ALCcontext_))   // make context current
		throw("failed to make context current");

	const ALCchar* name = nullptr;
	if (alcIsExtensionPresent(ALCdevice_, "ALC_ENUMERATE_ALL_EXT"))
		name = alcGetString(ALCdevice_, ALC_ALL_DEVICES_SPECIFIER);
	if (!name || alcGetError(ALCdevice_) != AL_NO_ERROR)
		name = alcGetString(ALCdevice_, ALC_DEVICE_SPECIFIER);
	printf("Opened \"%s\"\n", name);
}

AudioDevice::~AudioDevice()
{
	alcMakeContextCurrent(nullptr);
	alcDestroyContext(ALCcontext_);
	alcCloseDevice(ALCdevice_);
}

AudioSystem::AudioSystem(Engine *engine)
{
	engine_ = engine;
}

AudioSystem::~AudioSystem()
{
	auto iterator = engine_->GetComponentManager()->get_iterator<audio_component>();
	for (auto it = iterator.begin(); it != iterator.last(); ++it)
	{
		if (it.isValid())
		{
		
			alSourceStop((*it).p_Source);
			alDeleteSources(1, &(*it).p_Source);
		}
	}
}

void AudioSystem::PlayWithCrossfade(AudioSource& audio, ALuint buffer, float fade_time)
{
 	float fade_steps = 1/ fade_time;
	AudioSource audio2(engine_);
	audio2.setGain(0.0f);
	audio2.PlayAudio2D(buffer);
	std::thread hilo(&AudioSystem::CrossFading, this, &audio, &audio2, fade_steps);
	hilo.detach();
}
void AudioSystem::CrossFading(AudioSource* audio, AudioSource *audio2,float fade_time){
	auto AU1 = engine_->GetComponentManager()->get_component<audio_component>(audio->getEntity());
	auto AU2 = engine_->GetComponentManager()->get_component<audio_component>(audio2->getEntity());

	float fade_down = 1.0f;
	float fade_up = fade_time;
	do{
		fade_down -= fade_time;
		fade_up += fade_time;
		audio->setGain(fade_down);
		audio2->setGain(fade_up);
		std::this_thread::sleep_for(std::chrono::seconds(1));
	
	} while (fade_down >= 0);
	//audio->Stop();
	ALuint buffer = AU2->buffer_;
	//AU1->buffer_ = AU2->buffer_;
	//AU2->buffer_ = buffer;
	std::swap(AU1, AU2);
	AU2->buffer_ = buffer;
	alSourceStop(AU2->p_Source);
	alDeleteSources(1,&AU2->p_Source);
}
void AudioSystem::Update()
{
	auto iterator = engine_->GetComponentManager()->get_iterator<audio_component>();
	for (auto it = iterator.begin(); it != iterator.last(); ++it) {
		if (it.isValid())
		{
			auto &audio = (*it);
			if(audio.state == AL_PLAYING)
			{
				if (audio.sound_type == KSoundType::Audio_2D  && alGetError() == AL_NO_ERROR)
				{
					alGetSourcei(audio.p_Source, AL_SOURCE_STATE, &audio.state);
				}
				else if (audio.sound_type == KSoundType::Audio_3D && audio.state == AL_PLAYING && alGetError() == AL_NO_ERROR)
				{
					transform_component* listener_pos = nullptr;
					transform_component* source_pos = nullptr;
					if (audio.listener_parent_id != 0) {
						listener_pos = engine_->GetComponentManager()->get_component<transform_component>(audio.listener_parent_id);
					}
					if (audio.source_parent_id != 0) {
						source_pos = engine_->GetComponentManager()->get_component<transform_component>(audio.source_parent_id);
					}
					if (listener_pos) {
						audio.listener_position_[0] = listener_pos->worldposition.x;
						audio.listener_position_[1] = listener_pos->worldposition.y;
						audio.listener_position_[2] = listener_pos->worldposition.z;
					}
					if (source_pos) {
						audio.source_position[0] = source_pos->worldposition.x;
						audio.source_position[1] = source_pos->worldposition.y;
						audio.source_position[2] = source_pos->worldposition.z;
					}

					alListener3f(AL_POSITION, audio.listener_position_[0] / 10.0f, audio.listener_position_[1] / 10.0f, audio.listener_position_[2] / 10.0f);
					alSource3f(audio.p_Source, AL_POSITION, audio.source_position[0] / 10.0f, audio.source_position[1] / 10.0f, audio.source_position[2] / 10.0f);
					alGetSourcei(audio.p_Source, AL_SOURCE_STATE, &audio.state);
				}
				if (audio.calc_fft) {
					if (!audio.audiobuffer.empty()) {
						float elapsed_time = 0.0f;
						alGetSourcef(audio.p_Source, AL_SEC_OFFSET, &elapsed_time);
						calculateFFTAtTime(audio.audiobuffer, audio.sampleRate, elapsed_time, 512, audio.fftbuffer);
					}
					
				}
			}
		}
	}
}

void AudioSystem::calculateFFTAtTime(const std::vector<short>& audioBuffer, int sampleRate, double timeElapsed, int windowSize, std::vector<float>& fftbuffer) {
	// Calcular el índice de muestra correspondiente al tiempo transcurrido
	int sampleIndex = static_cast<int>(timeElapsed * sampleRate);

	// Asegurarse de que no excedemos los límites del buffer
	if (sampleIndex + windowSize > audioBuffer.size()) {
		std::cerr << "Ventana de tiempo excede los límites del buffer" << std::endl;
		return;
	}

	// Extraer el segmento de audio correspondiente
	std::vector<double> window(windowSize);
	for (int i = 0; i < windowSize; ++i) {
		window[i] = static_cast<double>(audioBuffer[sampleIndex + i]) / 32768.0; // Normalizar a [-1, 1]
	}
	fftbuffer.clear();
	// Crear arrays para FFTW
	fftw_complex* out = (fftw_complex*)fftw_malloc(sizeof(fftw_complex) * windowSize);
	fftw_plan p = fftw_plan_dft_r2c_1d(windowSize, window.data(), out, FFTW_ESTIMATE);

	// Ejecutar FFT
	fftw_execute(p);
	std::vector<float> magnitudes;
	// Imprimir resultados de la FFT
	for (int i = 0; i < windowSize / 2 + 1; ++i) {
		double real = out[i][0];
		double imag = out[i][1];
		double magnitude = std::sqrt(real * real + imag * imag);
		fftbuffer.push_back(static_cast<float>(magnitude));
		//std::cout << "Frecuencia " << i << ": " << magnitude << std::endl;
	}

	// Limpiar
	fftw_destroy_plan(p);
	fftw_free(out);
}



