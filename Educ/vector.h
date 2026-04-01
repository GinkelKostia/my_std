#pragma once

template <typename T>
class Vector {
private:
	T* _data;
	size_t _size;
	size_t _capacity;
	void ensure() {
		if (_size < _capacity) return;

		_capacity *= 2;

		T* new_data = static_cast<T*>(operator new(_capacity * sizeof(T)));
		for (int i = 0; i < _size; i++) {
			new(&new_data[i]) T(_data[i]);
			_data[i].~T();
		}

		operator delete(_data);
		_data = new_data;
	}
public:
	Vector():_data(nullptr), _size(0), _capacity(0) {}
	void push_back(T data) {
		if(_size >= _capacity) ensure();

		_data[_size] = data;
		++_size;
	}
	T& operator[](int index) { return _data[index]; }
	size_t size() const { return _size;  }
};