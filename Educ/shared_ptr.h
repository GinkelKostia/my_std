#pragma once

template<typename T>
class Shared_Ptr {
private:
	T* ptr;
	size_t* size;
public:
	Shared_Ptr(T* p) : ptr(p), size(new size_t(1)) {}
	Shared_Ptr(const Shared_Ptr& other) : ptr(other.ptr), size(other.size) { (*size)++; }
	~Shared_Ptr() {
		release();
	}
	void release() {
		if (size) {
			(*size)--;

			if (size == 0) {
				delete size;
				delete ptr;
			}
		}
	}
	Shared_Ptr& operator=(const Shared_Ptr& other) {
		if (this == &other) return;

		release();

		ptr = other.ptr;
		size = other.size;

		if(size) (*size)++;

		return *this;
	}
	T& operator*() {
		return *ptr;
	}
	T&operator->() {
		return ptr;
	}
	T* get() const {
		return ptr;
	}
	size_t ref_count() {
		return size ? *size : 0;
	}
};