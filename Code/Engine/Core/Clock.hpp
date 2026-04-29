#pragma once

#include <vector>

//-----------------------------------------------------------------------------------------------
class Clock
{
public:
	Clock();	
	Clock(const Clock& copy) = delete;
	explicit Clock(Clock& parent);
	~Clock();

	void	Reset();
	bool	isPaused();
	void	Pause();
	void	Unpause();
	void	TogglePause();

	void	SingleStepFrame();

	void	SetTimeScale(double timeScale);
	double	GetTimeScale() const;

	double	GetDeltaSeconds() const;
	double	GetTotalSeconds() const;
	double	GetFrameRate() const;
	int		GetFrameCount() const;
	bool	GetIsPaused() const;

public:
	static Clock& GetSystemClock();
	static void TickSystemClock();

protected:
	void Tick();
	void Advance(double deltaSeconds);
	void AddChild(Clock* childClock);
	void RemoveChild(Clock* childClock);

protected:
	Clock* m_parent = nullptr;
	std::vector<Clock*> m_children;

	double	m_lastUpdateTimeInSeconds	= 0.0;
	double	m_totalSeconds				= 0.0;
	double	m_deltaSeconds				= 0.0;
	int		m_frameCount				= 0;

	double	m_timeScale					= 1.0;
	bool	m_isPaused					= false;
	bool	m_pauseAfterFrame			= false;
	bool	m_stempSingleFrame			= false;

public:
	double	m_maxDeltaSeconds			= 0.1;
	double	m_minDeltaSeconds			= 1.f / 120.f;
};