#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace Gadget
{
	template <typename T, size_t Size>
	class RingBuffer
	{
	public:
		static_assert(Size > 0, "RingBuffer size must be > 0");

		RingBuffer()
		{
			data.reserve(Size);
		}

		void Add(T value)
		{
			if (!IsFull())
			{
				data.push_back(value);
				oldestIdx = 0;
				return;
			}

			data[oldestIdx] = value;
			oldestIdx++;
			if (oldestIdx >= data.size())
			{
				oldestIdx = 0;
			}
		}

		[[nodiscard]] const T& GetOldest() const
		{
			if (IsEmpty())
			{
				throw std::out_of_range("RingBuffer is empty");
			}
			
			return data[oldestIdx];
		}

		[[nodiscard]] const T& GetNewest() const
		{
			if (IsEmpty())
			{
				throw std::out_of_range("RingBuffer is empty");
			}

			const auto end = (oldestIdx == 0) ? data.size() : oldestIdx;
			const auto newestIdx = end - 1;
			return data[newestIdx];
		}

		[[nodiscard]] bool IsFull() const{ return data.size() >= Size; }
		[[nodiscard]] bool IsEmpty() const{ return data.empty(); }

		[[nodiscard]] std::vector<T>::iterator begin(){ return data.begin(); }
		[[nodiscard]] std::vector<T>::const_iterator begin() const{ return data.begin(); }
		[[nodiscard]] std::vector<T>::iterator end(){ return data.end(); }
		[[nodiscard]] std::vector<T>::const_iterator end() const{ return data.end(); }

	private:
		std::vector<T> data;
		size_t oldestIdx = 0;
	};
}
