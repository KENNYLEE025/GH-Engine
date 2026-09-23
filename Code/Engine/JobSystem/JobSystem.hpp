#pragma once


#include "Engine/JobSystem/Job.hpp"

#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <vector>

class JobWorkerThread;

//-------------------------------------------------------------------------
struct JobSystemConfig
{
	bool m_isEnabled = true;
};

//-------------------------------------------------------------------------
class JobSystem
{
	friend class JobWorkerThread;

public:
	JobSystem(JobSystemConfig const& config);
	~JobSystem();

	void Startup();
	void Shutdown();

	void BeginFrame();
	void EndFrame();

	void Update(float deltaSeconds);
	void Render() const;

	void MainThread();

	void QueueJob(Job* job);
	Job* RetrieveCompletedJob();

	bool HasPendingJobs();
	bool HasCompletedJobs();
	bool HasAnyJobs();

	void CompleteAllPendingJobs();
	void WaitForExecutingJobs();
	bool IsQuitting();

	void GetJobSystemStats(int& out_pendingJobsCount, int& out_executingJobsCount, int& out_completedJobsCount);

private:
	Job* MoveNextJobFromPendingToExecute();
	void MoveJobFromExecutingToComplete(Job* job);

private:
	JobSystemConfig m_config;
	int m_totalWorkerThreads = 0;

	std::atomic<bool> m_isQuitting = false;

	std::vector<JobWorkerThread*> m_workerThreads;

	std::deque<Job*> m_pendingJobs;
	std::mutex m_pendingJobsMutex;

	std::deque<Job*> m_executingJobs;
	std::mutex m_executingJobsMutex;

	std::deque<Job*> m_completedJobs;
	std::mutex m_completedJobsMutex;

	std::condition_variable m_hasPendingJobsConditionVariable;
};