#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Time.hpp"

Clock g_clock;

//-----------------------------------------------------------------------------------------------
Clock::Clock()
	: m_parent(nullptr)
	, m_isPaused(false)
	, m_pauseAfterFrame(false)
	, m_timeScale(1.0)
	, m_maxDeltaSeconds(0.1)
	, m_deltaSeconds(0.0)
	, m_totalSeconds(0.0)
	, m_frameCount(0)
	, m_lastUpdateTimeInSeconds(0.0)
{
	m_parent = nullptr;
}

//-----------------------------------------------------------------------------------------------
Clock::Clock(Clock& parent) : Clock()
{
	m_parent = &parent;
	m_parent->AddChild(this);
}

//-----------------------------------------------------------------------------------------------
Clock::~Clock()
{
	if (m_parent)
	{
		m_parent->RemoveChild(this);
	}
}

//-----------------------------------------------------------------------------------------------
void Clock::Reset()
{
	m_deltaSeconds = 0.0;
	m_frameCount = 0;
	m_lastUpdateTimeInSeconds = GetCurrentTimeSeconds();
	m_totalSeconds = 0.0;
}

//-----------------------------------------------------------------------------------------------
bool Clock::isPaused()
{
	return m_isPaused;
}

//-----------------------------------------------------------------------------------------------
void Clock::Pause()
{
	m_isPaused = true;
	m_pauseAfterFrame = false;
}

//-----------------------------------------------------------------------------------------------
void Clock::Unpause()
{
	m_isPaused = false;
	m_pauseAfterFrame = false;
}

//-----------------------------------------------------------------------------------------------
void Clock::TogglePause()
{
	m_isPaused = !m_isPaused;
}

//-----------------------------------------------------------------------------------------------
void Clock::SingleStepFrame()
{
	m_isPaused = false;
	m_pauseAfterFrame = true;
}

//-----------------------------------------------------------------------------------------------
void Clock::SetTimeScale(double timeScale)
{
	m_timeScale = timeScale;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetTimeScale() const
{
	return m_timeScale;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetDeltaSeconds() const
{
	return m_deltaSeconds;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetTotalSeconds() const
{
	return m_totalSeconds;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetFrameRate() const
{
	if (m_deltaSeconds <= 0.0)
	{
		return 0.0;
	}
	return 1.0 / m_deltaSeconds;
}

//-----------------------------------------------------------------------------------------------
int Clock::GetFrameCount() const
{
	return m_frameCount;
}

//-----------------------------------------------------------------------------------------------
bool Clock::GetIsPaused() const
{
	return m_isPaused;
}

//-----------------------------------------------------------------------------------------------
Clock& Clock::GetSystemClock()
{
	return g_clock;
}

//-----------------------------------------------------------------------------------------------
void Clock::TickSystemClock()
{
	g_clock.Tick();
}

//-----------------------------------------------------------------------------------------------
void Clock::Tick()
{
	double timeNow = GetCurrentTimeSeconds();
	if (m_lastUpdateTimeInSeconds == 0.0)
	{
		m_lastUpdateTimeInSeconds = timeNow;
		return;
	}

	double rawDeltaSeconds = timeNow - m_lastUpdateTimeInSeconds;
	m_lastUpdateTimeInSeconds = timeNow;
	
	if (rawDeltaSeconds < 0.0)
	{
		rawDeltaSeconds = 0.0;
	}

	if (rawDeltaSeconds > m_maxDeltaSeconds)
	{
		rawDeltaSeconds = m_maxDeltaSeconds;
	}

	Advance(rawDeltaSeconds);

	/*
	ASSERT_OR_DIE(m_parent == nullptr, "Tick should only be called on a root clock");

	double currentTimeSeconds = GetCurrentTimeSeconds();
	double deltaSeconds = currentTimeSeconds - m_lastUpdateTimeInSeconds;

	while (deltaSeconds < m_minDeltaSeconds)
	{
		std::this_thread::yield();
		currentTimeSeconds = GetCurrentTimeSeconds();
		deltaSeconds = currentTimeSeconds - m_lastUpdateTimeInSeconds;
	}

	if (deltaSeconds > m_maxDeltaSeconds)
	{
		deltaSeconds = currentTimeSeconds;
	}
	Advance(deltaSeconds);
	*/
}

//-----------------------------------------------------------------------------------------------
void Clock::Advance(double deltaSeconds)
{
	if (m_isPaused)
	{
		m_deltaSeconds = 0.0;
		if (m_pauseAfterFrame)
		{
			m_pauseAfterFrame = false;
		}

		for (Clock* child : m_children)
		{
			if (child) child->Advance(0.0);
		}
		return;
	}
	
	double scaledDelta = deltaSeconds * m_timeScale;

	m_deltaSeconds = scaledDelta;
	m_totalSeconds += m_deltaSeconds;
	m_frameCount++;

	for (Clock* childClock : m_children)
	{
		if (childClock)
		{
			childClock->Advance(m_deltaSeconds);
		}
	}

	if (m_pauseAfterFrame)
	{
		m_isPaused = true;
		m_pauseAfterFrame = false;
	}
}

//-----------------------------------------------------------------------------------------------
void Clock::AddChild(Clock* childClock)
{
	m_children.push_back(childClock);
}

//-----------------------------------------------------------------------------------------------
void Clock::RemoveChild(Clock* childClock)
{
	for (Clock*& clock : m_children)
	{
		if (clock == childClock)
		{
			clock = nullptr;
			return;
		}
	}
}