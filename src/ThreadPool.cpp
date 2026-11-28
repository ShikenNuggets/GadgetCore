#include "ThreadPool.hpp"

#include <algorithm>

#include "Assert.hpp"

using namespace Gadget;

ThreadPool::~ThreadPool()
{
	Stop();
}

void ThreadPool::Start()
{
	size_t numThreadsToSpawn = 1;

	auto numHardwareThreads = std::thread::hardware_concurrency();
	if (numHardwareThreads > 1)
	{
		numThreadsToSpawn = numHardwareThreads - 1;
	}
	
	Start(numThreadsToSpawn);
}

void ThreadPool::Start(size_t numThreads)
{
	GADGET_ASSERT(threads.empty(), "ThreadPool::Start called while threads are still active. You must call Stop before restarting");
	if (!threads.empty())
	{
		return;
	}
	
	GADGET_BASIC_ASSERT(numThreads > 0);
	numThreads = std::max<size_t>(numThreads, 1);
	for (size_t i = 0; i < numThreads; i++)
	{
		threads.emplace_back([this](const std::stop_token& stopToken)
		{
			ThreadLoop(stopToken);
		});
	}
}

void ThreadPool::Stop()
{
	for (auto& thread : threads)
	{
		thread.request_stop();
	}

	threads.clear();
}

void ThreadPool::QueueJob(const std::function<void()>& job)
{
	++pendingOrActiveJobs;
	jobs.Push(job);
}

void ThreadPool::QueueJob(std::function<void()>&& job)
{
	++pendingOrActiveJobs;
	jobs.Push(std::move(job));
}

bool ThreadPool::IsBusy() const
{
	return pendingOrActiveJobs > 0;
}

void ThreadPool::ThreadLoop(const std::stop_token& stopToken)
{
	std::function<void()> job;
	while (jobs.WaitAndPop(job, stopToken))
	{
		job();
		--pendingOrActiveJobs;
	}
}
