#include "Engine/JobSystem/JobSystem.hpp"

#include "Engine/JobSystem/JobWorkerThread.hpp"

#include "Engine/Core/EngineCommon.hpp"

#include <thread>

//-------------------------------------------------------------------------
JobSystem::JobSystem(JobSystemConfig const& config)
	: m_config(config)
{
}

//-------------------------------------------------------------------------
JobSystem::~JobSystem()
{
	if (!m_config.m_isEnabled)	return;

	// Finish outstanding jobs
	CompleteAllPendingJobs();

	// Notify all workers to quit
	m_isQuitting = true;

	// Wake sleeping workers
	m_hasPendingJobsConditionVariable.notify_all();

	// Join workers
	for (JobWorkerThread* workerThread : m_workerThreads)
	{
		if (workerThread)
		{
			workerThread->JoinThread();
		}
	}

	// Delete workers
	for (JobWorkerThread* workerThread : m_workerThreads)
	{
		delete workerThread;
	}

	m_workerThreads.clear();

	// Destory leftover completed jobs
	{
		std::lock_guard<std::mutex> lock(m_completedJobsMutex);

		while (!m_completedJobs.empty())
		{
			delete m_completedJobs.front();
			m_completedJobs.pop_front();
		}
	}

	m_totalWorkerThreads = 0;
}

//-------------------------------------------------------------------------
void JobSystem::Startup()
{
	if (!m_config.m_isEnabled)	return;
	m_isQuitting = false;

	unsigned int hardwareThreads = (int)std::thread::hardware_concurrency();
	int numCores = (int)hardwareThreads;
	
	int coreDifferential = 1;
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

//-------------------------------------------------------------------------
void JobSystem::Shutdown()
{

}

//-------------------------------------------------------------------------
void JobSystem::BeginFrame()
{

}

//-------------------------------------------------------------------------
void JobSystem::EndFrame()
{

}

//-------------------------------------------------------------------------
void JobSystem::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}

//-------------------------------------------------------------------------
void JobSystem::Render() const
{

}

//-------------------------------------------------------------------------
void JobSystem::QueueJob(Job* job)
{
	if (!job)	return;
	
	// Braces are intended to release the mutex before waking a worker
	{
		std::lock_guard<std::mutex> lock(m_pendingJobsMutex);
		m_pendingJobs.push_back(job);
	}

	m_hasPendingJobsConditionVariable.notify_one();
}

//-------------------------------------------------------------------------
Job* JobSystem::RetrieveCompletedJob()
{
	std::lock_guard<std::mutex> lock(m_completedJobsMutex);

	if (m_completedJobs.empty())	return nullptr;

	Job* job = m_completedJobs.front();
	m_completedJobs.pop_front();
	return job;
}

//-------------------------------------------------------------------------
bool JobSystem::HasPendingJobs()
{
	std::lock_guard<std::mutex> lock(m_pendingJobsMutex);
	return !m_pendingJobs.empty();
}

//-------------------------------------------------------------------------
bool JobSystem::HasCompletedJobs()
{
	std::lock_guard<std::mutex> lock(m_completedJobsMutex);
	return !m_completedJobs.empty();
}

//-------------------------------------------------------------------------
bool JobSystem::HasAnyJobs()
{
	bool hasPending = false;
	bool hasExecuting = false;
	bool hasCompleted = false;

	{
		std::lock_guard<std::mutex> lock(m_pendingJobsMutex);
		hasPending = !m_pendingJobs.empty();
	}

	{
		std::lock_guard<std::mutex> lock(m_executingJobsMutex);
		hasExecuting = !m_executingJobs.empty();
	}

	{
		std::lock_guard<std::mutex> lock(m_completedJobsMutex);
		hasCompleted = !m_completedJobs.empty();
	}

	return hasPending || hasExecuting || hasCompleted;
}

//-------------------------------------------------------------------------
void JobSystem::CompleteAllPendingJobs()
{
	while (true)
	{
		bool hasPendingJobs = false;
		bool hasExecutingJobs = false;

		{
			std::lock_guard<std::mutex> lock(m_pendingJobsMutex);
			hasPendingJobs = !m_pendingJobs.empty();
		}

		{
			std::lock_guard<std::mutex> lock(m_executingJobsMutex);
			hasExecutingJobs = !m_executingJobs.empty();
		}

		if (!hasPendingJobs && !hasExecutingJobs)
		{
			break;
		}

		std::this_thread::yield();
	}
}

//-------------------------------------------------------------------------
void JobSystem::WaitForExecutingJobs()
{
	while (true)
	{
		bool hasExecutingJobs = false;

		{
			std::lock_guard<std::mutex> lock(m_executingJobsMutex);
			hasExecutingJobs = !m_executingJobs.empty();
		}

		if (!hasExecutingJobs)	break;	// Wait to allow another runnable thread to use this core
		std::this_thread::yield();
	}
}

//-------------------------------------------------------------------------
bool JobSystem::IsQuitting()
{
	return m_isQuitting;
}

//-------------------------------------------------------------------------
void JobSystem::GetJobSystemStats(int& out_pendingJobsCount, int& out_executingJobsCount, int& out_completedJobsCount)
{
	{
		std::lock_guard<std::mutex> lock(m_pendingJobsMutex);
		out_pendingJobsCount = (int)m_pendingJobs.size();
	}

	{
		std::lock_guard<std::mutex> lock(m_executingJobsMutex);
		out_executingJobsCount = (int)m_executingJobs.size();
	}

	{
		std::lock_guard<std::mutex> lock(m_completedJobsMutex);
		out_completedJobsCount = (int)m_completedJobs.size();
	}
}

//-------------------------------------------------------------------------
Job* JobSystem::MoveNextJobFromPendingToExecute()
{
	Job* job = nullptr;

	{
		std::lock_guard<std::mutex> pendingLock(m_pendingJobsMutex);
		if (m_pendingJobs.empty())	return nullptr;

		job = m_pendingJobs.front();
		m_pendingJobs.pop_front();
	}

	{
		std::lock_guard<std::mutex> executingLock(m_executingJobsMutex);
		m_executingJobs.push_back(job);
	}

	return job;
}

//-------------------------------------------------------------------------
void JobSystem::MoveJobFromExecutingToComplete(Job* job)
{
	if (!job)	return;

	{
		std::lock_guard<std::mutex> executingLock(m_executingJobsMutex);

		for (auto iterator = m_executingJobs.begin(); iterator != m_executingJobs.end(); iterator++)
		{
			if (*iterator == job)
			{
				m_executingJobs.erase(iterator);
				break;
			}
		}
	}

	{
		std::lock_guard<std::mutex> completedLock(m_completedJobsMutex);
		m_completedJobs.push_back(job);
	}
}