#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <utility>

namespace Gadget
{
	template <class T>
	class ThreadSafeQueue
	{
	public:
		void Push(const T& inValue)
		{
			{
				auto lock = std::scoped_lock(queueMutex);
				internalQueue.push(inValue);
			}
			
			queueCondition.notify_one();
		}

		void Push(T&& inValue)
		{
			{
				auto lock = std::scoped_lock(queueMutex);
				internalQueue.push(std::move(inValue));
			}
			
			queueCondition.notify_one();
		}

		template <typename... Args>
		void Emplace(Args&&... args)
		{
			{
				auto lock = std::scoped_lock(queueMutex);
				internalQueue.emplace(std::forward<Args>(args)...);
			}
			
			queueCondition.notify_one();
		}

		bool Pop(T& outValue)
		{
			auto lock = std::scoped_lock(queueMutex);

			if (internalQueue.empty())
			{
				return false;
			}

			outValue = std::move(internalQueue.front());
			internalQueue.pop();
			return true;
		}

		bool WaitAndPop(T& outValue)
		{
			auto lock = std::unique_lock(queueMutex);
			queueCondition.wait(lock, [&](){ return !internalQueue.empty() || stopRequested; });

			if (internalQueue.empty())
			{
				return false;
			}

			outValue = std::move(internalQueue.front());
			internalQueue.pop();
			return true;
		}

		void RequestStop()
		{
			{
				auto lock = std::scoped_lock(queueMutex);
				stopRequested = true;
			}

			queueCondition.notify_all();
		}

		void ResetStop()
		{
			auto lock = std::scoped_lock(queueMutex);
			stopRequested = false;
		}

		void Clear()
		{
			auto lock = std::unique_lock(queueMutex);
			internalQueue = {};
		}

		bool IsEmpty() const
		{
			auto lock = std::scoped_lock(queueMutex);
			return internalQueue.empty();
		}

	private:
		mutable std::mutex queueMutex;
		std::condition_variable queueCondition;
		std::queue<T> internalQueue;
		bool stopRequested = false;
	};
}
