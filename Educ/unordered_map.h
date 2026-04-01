#pragma once

#include <vector>
#include <xhash>

using namespace std;

template<typename Key, typename Value>
class Unordered_Map {
private:
	struct Node {
		Key key;
		Value value;
		Node* next;

		Node(const Key& k, const Value& val): key(k), value(val), next(nullptr) {}
	};

	vector<Node*> _data;

	float max_load = 1.0;
	size_t _buckets = 8;
	size_t _currSize = 0;

	void bucketClear() {
		for (Node* head : _data) {
			Node* curr = head;
			while (curr) {
				Node* temp = curr;
				curr = curr->next;
				delete(temp);
			}
		}
	}
	void rehash(size_t buckets) {
		vector<Node*> tmp = move(_data);

		_buckets = buckets;
		_data.clear();
		_data.resize(buckets);
		_currSize = 0;

		for (Node* node : tmp) {
			Node* curr = node;
			while (curr) {
				insert(curr->key, curr->value);
				Node* t = curr;
				curr = curr->next;
				delete t;
			}
		}
	}
public:
	explicit Unordered_Map() { _data.resize(_buckets, nullptr); }
	~Unordered_Map() { bucketClear(); }
	size_t size() const { return _currSize; }
	size_t bucket_size() const { return _buckets; }
	size_t index(const Key& key) const { return hash<Key>{}(key) % _buckets; }
	float loadFactor() const { return static_cast<float>(_currSize) / _buckets; }

	void insert(Key key, Value val) {
		size_t idx = index(key);
		Node* node = _data[idx];

		while (node) {
			if (node->key == key) {
				node->value = val;
				return;
			}
			node = node->next;
		}

		Node* newNode = new Node(key, val);
		newNode->next = _data[idx];
		_data[idx] = newNode;
		++_currSize;

		if (loadFactor() > max_load)
			rehash(_buckets * 2);
	}

	void erase(Key key) {
		size_t idx = index(key);
		Node* curr = _data[idx];
		Node* prev = nullptr;

		while (curr) {
			if (curr->key == key) {
				if (prev) {
					prev->next = curr->next;
				}
				else {
					_data[idx] = curr->next;
				}

				--_currSize;
				delete curr;
				return;
			}
			prev = curr;
			curr = curr->next;
		}
		
	}

	void print() const {
		for (Node* head : _data) {
			while (head) {
				cout << head->key.a << " " << head->key.b << " " << head->value << endl;
				head = head->next;
			}
		}
	}
};