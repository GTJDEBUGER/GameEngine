#pragma once


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/Vec3.hpp"
#include "ThirdParty/fmod/fmod.hpp"
#include "Game/EngineBuildPreferences.hpp"
#include <string>
#include <vector>
#include <map>


//-----------------------------------------------------------------------------------------------
typedef size_t SoundID;
typedef size_t SoundPlaybackID;
constexpr size_t MISSING_SOUND_ID = (size_t)(-1); // for bad SoundIDs and SoundPlaybackIDs


//-----------------------------------------------------------------------------------------------
class AudioSystem;

enum class GlobalAudioStyle {
	UNDERWATER,
	COUNT
};

//------------------------------------------------------------------------------------------------
struct AudioConfig
{
#if defined( ENGINE_DISABLE_AUDIO )
	bool		m_isEnabled = false;
#else
	bool		m_isEnabled = true;
#endif
};


/////////////////////////////////////////////////////////////////////////////////////////////////
class AudioSystem
{
public:
	AudioSystem(AudioConfig const& config);
	virtual ~AudioSystem();

public:
	void						Startup();
	void						Shutdown();
	virtual void				BeginFrame();
	virtual void				EndFrame();

#if !defined( ENGINE_DISABLE_AUDIO )
	virtual SoundID				CreateOrGetSound(std::string const& soundFilePath, bool is3D=false);
	virtual SoundPlaybackID		StartSound(SoundID soundID, bool isLooped = false, float volume = 1.f, float balance = 0.0f, float speed = 1.0f, bool isPaused = false);
	virtual SoundPlaybackID     StartSoundAt(SoundID soundID, Vec3 const& position, bool isLooped = false, float volume = 1.f, float balance = 0.0f, float speed = 1.0f, bool isPaused = false, float minDistance = 5.f, float maxDistance = 75.f);
	virtual void                UpdateListener(int listenerIndex, Vec3 const& position, Vec3 const& forward, Vec3 const& up);
	virtual void				StopSound(SoundPlaybackID soundPlaybackID);
	virtual void				SetSoundPlaybackVolume(SoundPlaybackID soundPlaybackID, float volume);	// volume is in [0,1]
	virtual void				SetSoundPlaybackBalance(SoundPlaybackID soundPlaybackID, float balance);	// balance is in [-1,1], where 0 is L/R centered
	virtual void				SetSoundPlaybackSpeed(SoundPlaybackID soundPlaybackID, float speed);		// speed is frequency multiplier (1.0 == normal)
	virtual void                SetSoundPlaybackRestart(SoundPlaybackID soundPlaybackID);

	virtual void				ValidateResult(FMOD_RESULT result);

	virtual void                SetGlobalStyleWeight(GlobalAudioStyle style, float weight);
	virtual void                Set3DAudioEnabled(bool enabled);

protected:
	FMOD::System* m_fmodSystem;
	std::map< std::string, SoundID >	m_registeredSoundIDs;
	std::vector< FMOD::Sound* >			m_registeredSounds;
	FMOD::ChannelGroup*                 m_masterChannelGroup = nullptr;
	FMOD::DSP*                          m_styleDSPs[(int)GlobalAudioStyle::COUNT] = { nullptr };
	bool                                m_is3DAudioEnabled = true;
#endif // !defined( ENGINE_DISABLE_AUDIO )
	AudioConfig							m_config;
};

