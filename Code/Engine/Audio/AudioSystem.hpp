#pragma once


//-----------------------------------------------------------------------------------------------
#include "ThirdParty/fmod/fmod.hpp"
#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Math/Vec3.hpp"
#include <string>
#include <vector>
#include <map>


//-----------------------------------------------------------------------------------------------
typedef size_t SoundID;
typedef size_t SoundPlaybackID;
constexpr size_t MISSING_SOUND_ID = (size_t)(-1); // for bad SoundIDs and SoundPlaybackIDs


//-----------------------------------------------------------------------------------------------
class AudioSystem;


//------------------------------------------------------------------------------------------------
struct AudioConfig
{
#if defined( ENGINE_DISABLE_AUDIO )
	bool		m_isEnabled = false;
#else
	bool		m_isEnabled = true;
#endif
};

//------------------------------------------------------------------------------------------------
enum AudioSoundType
{
	TWO_DIMENSIONAL,
	THREE_DIMENSIONAL,
	NUM_SOUND_TYPES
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
	virtual SoundID				CreateOrGetSound(std::string const& soundFilePath, AudioSoundType = AudioSoundType::TWO_DIMENSIONAL);
	virtual SoundPlaybackID		StartSound(SoundID soundID, bool isLooped = false, float volume = 1.f, float balance = 0.0f, float speed = 1.0f, bool isPaused = false);
	virtual void				StopSound(SoundPlaybackID soundPlaybackID);
	virtual void				SetSoundPlaybackVolume(SoundPlaybackID soundPlaybackID, float volume);	// volume is in [0,1]
	virtual void				SetSoundPlaybackBalance(SoundPlaybackID soundPlaybackID, float balance);	// balance is in [-1,1], where 0 is L/R centered
	virtual void				SetSoundPlaybackSpeed(SoundPlaybackID soundPlaybackID, float speed);		// speed is frequency multiplier (1.0 == normal)

	virtual void				SetSoundPlaybackPosition(SoundPlaybackID soundPlaybackID, unsigned int positionMilliseconds);

	virtual void				ValidateResult(FMOD_RESULT result);

	void						SetNumListeners(int numListeners);
	void						UpdateListener(int listenerIndex, const Vec3& listenerPosition, const Vec3& listenerForward, const Vec3& listenerUp);
	virtual	SoundPlaybackID		StartSoundAt(SoundID soundID, const Vec3& soundPosition, bool isLooped = false, float volume = 1.f, float balance = 1.f, float speed = 1.f, bool isPaused = false);
	virtual void				SetSoundPosition(SoundPlaybackID soundPlaybackID, const Vec3& soundPosition);
	bool						IsPlaying(SoundPlaybackID soundPlaybackID);

public:
	AudioSoundType				m_soundType = TWO_DIMENSIONAL;
	Vec3						m_position;
	int							m_numListeners = 0;


protected:
	FMOD::System* m_fmodSystem;
	std::map< std::string, SoundID >	m_registeredSoundIDs;
	std::vector< FMOD::Sound* >			m_registeredSounds;
#endif // !defined( ENGINE_DISABLE_AUDIO )
	AudioConfig							m_config;
};

