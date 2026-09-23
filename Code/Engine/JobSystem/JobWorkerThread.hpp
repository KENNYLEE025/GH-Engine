#pragma once

#include <thread>

//-------------------------------------------------------------------------
class JobSystem;

//-------------------------------------------------------------------------
class JobWorkerThread
{
public:
	JobWorkerThread(int threadID, JobSystem* jobSystem);
	~JobWorkerThread();

	void StartThread();
	void JoinThread();

	int GetThreadID() const;

private:
	void MainThread();

private:
	int m_threadID = -1;
	JobSystem* m_jobSystem = nullptr;
	std::thread* m_thread = nullptr;
};