#include "Engine/JobSystem/JobWorkerThread.hpp"

#include "Engine/JobSystem/JobSystem.hpp"

//-------------------------------------------------------------------------
JobWorkerThread::JobWorkerThread(int threadID, JobSystem* jobSystem)
	: m_jobSystem (jobSystem)
{
	m_threadID = threadID;
	m_thread = nullptr;
}

//-------------------------------------------------------------------------
JobWorkerThread::~JobWorkerThread()
{
	if (m_thread)
	{
		if (m_thread->joinable())
		{
			m_thread->join();
		}
		delete m_thread;
		m_thread = nullptr;
	}
}

//-------------------------------------------------------------------------
void JobWorkerThread::StartThread()
{
	m_thread = new std::thread(&JobWorkerThread::MainThread, this);
}

//-------------------------------------------------------------------------
void JobWorkerThread::JoinThread()
{
	if (m_thread != nullptr && m_thread->joinable())
	{
		m_thread->join();
	}
}

//-------------------------------------------------------------------------
int JobWorkerThread::GetThreadID() const
{
	return m_threadID;
}

//-------------------------------------------------------------------------
void JobWorkerThread::MainThread()
{
	while (!m_jobSystem->IsQuitting())
	{
		Job* job = m_jobSystem->MoveNextJobFromPendingToExecute();
		if (job)
		{
			job->Execute();
			m_jobSystem->MoveJobFromExecutingToComplete(job);
			continue;
		}

		std::unique_lock<std::mutex> lock(m_jobSystem->m_pendingJobsMutex);
		while (m_jobSystem->m_pendingJobs.empty() && !m_jobSystem->IsQuitting())
		{
			m_jobSystem->m_hasPendingJobsConditionVariable.wait(lock);
		}
	}
}