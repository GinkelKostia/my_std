#pragma once

class String {
private:
	char* _data;
	size_t _size;
	size_t _capacity;

public:
	String() {
		_size = 0;
		_capacity = 1;
		_data = new char[_capacity];
		_data[0] = '\0';
	}
	~String() { delete[] _data; }
	String(const String& str) {
		_size = str._size;
		_capacity = str._capacity;

		_data = new char[_capacity];
		memcpy(_data, str._data, _size+1);
	}
	String(const char* str) {
		_size = strlen(str);
		_capacity = _size + 1;

		_data = new char[_capacity];
		strcpy_s(_data, _size + 1, str);
	}
	size_t length() const { return _size; }
	size_t capacity() const { return _capacity; }
	char& operator[](int index) {
		return _data[index];
	}
	const char* c_str() const { return _data; }
	String& operator=(const String& str) {
		if (&str == this) return *this;

		delete[] _data;

		_size = str._size;
		_capacity = str._capacity;

		_data = new char[_capacity];
		memcpy(_data, str._data, _size + 1);
	}
	void push_back(char ch) {
		if (_size + 1 >= _capacity) {
			_capacity *= 2;
			char* temp_data = new char[_capacity];
			memcpy(temp_data, _data, _size + 1);

			delete[] _data;
			
			_data = temp_data;
		}

		_data[_size] = ch;
		++_size;
		_data[_size] = '\0';
	}
};