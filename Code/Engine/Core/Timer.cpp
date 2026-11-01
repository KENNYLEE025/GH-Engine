#include "Engine/Core/Timer.hpp"

//-----------------------------------------------------------------------------------------------
Timer::Timer(double period, const Clock* clock)
{
	m_clock = clock;
	m_period = period;
}

//-----------------------------------------------------------------------------------------------
void Timer::Start()
{
	if (!m_clock)
	{
		return;
	}

	m_startTime = m_clock->GetTotalSeconds();
}

//-----------------------------------------------------------------------------------------------
void Timer::Stop()
{
	m_startTime = -1.0;
}

//-----------------------------------------------------------------------------------------------
double Timer::GetElapsedTime() const
{
	if (IsStopped() || !m_clock)
	{
		return 0.0;
	}
	return m_clock->GetTotalSeconds() - m_startTime;
}

//-----------------------------------------------------------------------------------------------
double Timer::GetElapsedFraction() const
{
	if (m_period <= 0.0)
	{
		return 0.0;
	}
	return GetElapsedTime() / m_period;
}

//-----------------------------------------------------------------------------------------------
bool Timer::IsStopped() const
{
	return m_startTime < 0.0;
}

//-----------------------------------------------------------------------------------------------
bool Timer::HasPeriodElapsed() const
{
	if (IsStopped())
	{
		return false;
	}

	if (GetElapsedTime() < m_period)
	{
		return false;
	}
	return true;
}
 

//-----------------------------------------------------------------------------------------------
bool Timer::DecrementPeriodIfElapsed()
{
	if (!HasPeriodElapsed())
	{
		return false;
	}
	m_startTime += m_period;
	return true;
}