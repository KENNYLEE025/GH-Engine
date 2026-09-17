#include "Engine/JobSystem/JobSystem.hpp"

#include "Engine/JobSystem/JobWorkerThread.hpp"

#include "Engine/Core/EngineCommon.hpp"

#include <thread>

JobSystem::JobSystem(JobSystemConfig const& config)
	: m_config(config)
{
}

JobSystem::~JobSystem()
{
}

void JobSystem::Startup()
{
	int numCores = (int)std::thread::hardware_concurrency();
	int coreDifferential = 4;
	m_totalWorkerThreads = numCores - coreDifferential;

	if (m_totalWorkerThreads < 1)
	{
		m_totalWorkerThreads = 1;
	}

	for (int workerIndex = 0; workerIndex < m_totalWorkerThreads; workerIndex++)
	{
		JobWorkerThread* workerThread = new JobWorkerThread(workerIndex, this);
		m_workerThreads.push_back(workerThread);

		workerThread->StartThread();
	}
}

void JobSystem::Shutdown()
{

}

void JobSystem::BeginFrame()
{

}

void JobSystem::EndFrame()
{

}

void JobSystem::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}

void JobSystem::Render() const
{

}