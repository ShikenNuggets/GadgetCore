#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>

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
				const auto idx = (buffer->oldestIdx + offset) % buffer->count;
				return *buffer->data[idx];
			}

			Iterator& operator++()
			{
				++offset;
				return *this;
			}

			bool operator==(const Iterator& other) const = default;
		};

		RingBuffer() = default;

		template <typename... Args>
		void Emplace(Args&&... args)
		{
			if (!IsFull())
			{
				data[count].emplace(std::forward<Args>(args)...);
				++count;
				return;
			}

			data[oldestIdx].emplace(std::forward<Args>(args)...);
			oldestIdx++;
			if (oldestIdx >= Size)
			{
				oldestIdx = 0;
			}
		}

		void Add(const T& value)
		{
			Emplace(value);
		}

		void Add(T&& value)
		{
			Emplace(std::move(value));
		}

		[[nodiscard]] const T& GetOldest() const
		{
			if (IsEmpty())
			{
				throw std::out_of_range("RingBuffer is empty");
			}
			
			return *data[oldestIdx];
		}

		[[nodiscard]] const T& GetNewest() const
		{
			if (IsEmpty())
			{
				throw std::out_of_range("RingBuffer is empty");
			}

			const auto end = (oldestIdx == 0) ? count : oldestIdx;
			const auto newestIdx = end - 1;
			return *data[newestIdx];
		}

		[[nodiscard]] bool IsFull() const{ return count >= Size; }
		[[nodiscard]] bool IsEmpty() const{ return count == 0; }

		[[nodiscard]] Iterator<false> begin(){ return Iterator<false>{ this, 0 }; }
		[[nodiscard]] Iterator<true> begin() const{ return Iterator<true>{ this, 0 }; }
		[[nodiscard]] Iterator<false> end(){ return Iterator<false>{ this, count }; }
		[[nodiscard]] Iterator<true> end() const{ return Iterator<true>{ this, count }; }

	private:
		std::array<std::optional<T>, Size> data{}; // TODO: Replace with std::inplace_vector in C++26
		size_t count = 0;
		size_t oldestIdx = 0;
	};
}
