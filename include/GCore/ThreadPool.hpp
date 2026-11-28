#pragma once

#include <atomic>
#include <functional>
#include <thread>
#include <vector>

#include "ThreadSafeQueue.hpp"

namespace Gadget
{
	class ThreadPool
	{
	public:
		ThreadPool() = default;
		~ThreadPool();

		ThreadPool(const ThreadPool& other) = delete;
		ThreadPool(ThreadPool&& other) = delete;
		ThreadPool& operator=(const ThreadPool& other) = delete;
		ThreadPool& operator=(ThreadPool&& other) = delete;

		void Start();
		void Start(size_t numThreads);
		void Stop();
		void QueueJob(const std::function<void()>& job);
		void QueueJob(std::function<void()>&& job);

		bool IsBusy() const;

	private:
		std::atomic<size_t> pendingOrActiveJobs = 0;
		std::vector<std::jthread> threads;
		ThreadSafeQueue<std::function<void()>> jobs;

		void ThreadLoop(const std::stop_token& stopToken);
	};
}
