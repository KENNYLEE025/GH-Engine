#pragma once

struct JobSystemConfig
{
	bool m_isEnabled = true;
};

class JobSystem
{
public:
	JobSystem(JobSystemConfig const& config);
	~JobSystem();

	virtual void Execute();

public:
	JobSystemConfig m_config;
};