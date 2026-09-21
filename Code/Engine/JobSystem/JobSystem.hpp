#pragma once

#include <vector>

class Job;
class JobWorkerThread;

struct JobSystemConfig
{
	bool m_isEnabled = true;
};

class JobSystem
{
public:
	JobSystem(JobSystemConfig const& config);
	~JobSystem();

	void Startup();
	void Shutdown();

	void BeginFrame();
	void EndFrame();

	void Update(float deltaSeconds);
	void Render() const;

public:
	JobSystemConfig m_config;
	int m_totalWorkerThreads = 0;

	std::vector<JobWorkerThread*> m_workerThreads;


};