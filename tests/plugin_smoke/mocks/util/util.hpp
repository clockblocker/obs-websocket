#pragma once

#include <util/base.h>

template <typename T>
class BPtr {
	T *ptr = nullptr;

public:
	BPtr() = default;
	BPtr(T *p) : ptr(p) {}
	~BPtr() { bfree(ptr); }

	BPtr(const BPtr &) = delete;
	BPtr &operator=(const BPtr &) = delete;

	BPtr(BPtr &&other) noexcept : ptr(other.ptr) { other.ptr = nullptr; }
	BPtr &operator=(BPtr &&other) noexcept
	{
		if (this != &other) {
			bfree(ptr);
			ptr = other.ptr;
			other.ptr = nullptr;
		}
		return *this;
	}

	BPtr &operator=(T *p)
	{
		bfree(ptr);
		ptr = p;
		return *this;
	}

	operator T *() const { return ptr; }
	T *Get() const { return ptr; }
	explicit operator bool() const { return ptr != nullptr; }
};
