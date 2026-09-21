#include "Engine/JobSystem/JobWorkerThread.hpp"

JobWorkerThread::JobWorkerThread(int threadID, JobSystem* jobSystem)
	: m_jobSystem (jobSystem)
{
	m_threadID = threadID;
	m_thread = nullptr;
}

JobWorkerThread::~JobWorkerThread()
{
	if (m_thread)
	{
		m_thread->join();

		delete m_thread;
		m_thread = nullptr;
	}
}

void JobWorkerThread::StartThread()
{
	m_thread = new std::thread(&JobWorkerThread::MainThread, this);
}

void JobWorkerThread::JoinThread()
{
	if (m_thread != nullptr && m_thread->joinable())
	{
		m_thread->join();
	}
}

int JobWorkerThread::GetThreadID() const
{
	return m_threadID;
}

void JobWorkerThread::MainThread()
{
}
