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

		template <bool IsConst>
		struct Iterator
		{
			using BufferPtr = std::conditional_t<IsConst, const RingBuffer*, RingBuffer*>;
			using Ref = std::conditional_t<IsConst, const T&, T&>;

			BufferPtr buffer;
			size_t offset;

			Ref operator*() const
			{
				const auto idx = (buffer->oldestIdx + offset) % buffer->data.size();
				return buffer->data[idx];
			}

			Iterator& operator++()
			{
				++offset;
				return *this;
			}

			bool operator==(const Iterator& other) const = default;
		};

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

		[[nodiscard]] Iterator<false> begin(){ return Iterator<false>{ this, 0 }; }
		[[nodiscard]] Iterator<true> begin() const{ return Iterator<true>{ this, 0 }; }
		[[nodiscard]] Iterator<false> end(){ return Iterator<false>{ this, data.size() }; }
		[[nodiscard]] Iterator<true> end() const{ return Iterator<true>{ this, data.size() }; }

	private:
		std::vector<T> data;
		size_t oldestIdx = 0;
	};
}
