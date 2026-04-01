#pragma once

enum class Color {
	Red, Black
};
template <typename Key, typename Value>
class Map {
private:
	struct Node {
		Key key;
		Value value;
		Color color;

		Node* left;
		Node* right;
		Node* parent;

		Node(Key k, Value val, Color col, Node* l, Node* r, Node* par) : key(k), value(val), color(col), left(l), right(r), parent(par) {}
	};

	
	Node* NIL = nullptr;
	size_t m_size = 0;
	void left_rotate(Node* x) {
		Node* y = x->right;
		x->right = y->left;
		if (y->left != NIL) {
			y->left->parent = x;
		}

		y->parent = x->parent;
		if (x->parent == NIL) {
			head = y;
		}
		else if (x->parent->left == x) {
			x->parent->left = y;
		}
		else {
			x->parent->right = y;
		}

		y->left = x;
		x->parent = y;
	}
	void right_rotate(Node* y) {
		Node* x = y->left;
		y->left = x->right;
		if (x->right != NIL) {
			x->right->parent = y;
		}

		x->parent = y->parent;
		if (y->parent == NIL) {
			head = x;
		}
		else if (y->parent->right == y) y->parent->right = x;
		else y->parent->left = x;

		x->right = y;
		y->parent = x;
	}
	void recolor(Node* node) {
		while (node->parent->color == Color::Red) {
			if (node->parent->parent->left == node->parent) {
				Node* uncle = node->parent->parent->right;
				if (uncle->color == Color::Red) {
					node->parent->color = Color::Black;
					uncle->color = Color::Black;
					node->parent->parent->color = Color::Red;
					node = node->parent->parent;
				}
				else {
					if (node == node->parent->right) {
						node = node->parent;
						left_rotate(node);
					}
					node->parent->color = Color::Black;
					node->parent->parent->color = Color::Red;
					right_rotate(node->parent->parent);
				}
			}
			else {
				Node* uncle = node->parent->parent->left;
				if (uncle->color == Color::Red) {
					node->parent->color = Color::Black;
					uncle->color = Color::Black;
					node->parent->parent->color = Color::Red;
					node = node->parent->parent;
				}
				else {
					if (node->parent->right == node) {
						node = node->parent;
						right_rotate(node);
					}
					node->parent->color = Color::Black;
					node->parent->parent->color = Color::Red;
					left_rotate(node->parent->parent);	
				}
			}
		}

		head->color = Color::Black;
	}
	void delete_tree(Node* node) {
		if (node == NIL) {
			return;
		}

		if(node->left != NIL) delete_tree(node->left);
		if(node->right != NIL) delete_tree(node->right);
		
		delete node;
	}
public:
	Node* head = nullptr;

	Map(){
		NIL = new Node(Key{}, Value{}, Color::Black, nullptr, nullptr, nullptr);
		NIL->left = NIL; 
		NIL->right = NIL;
		NIL->parent = NIL;

		head = NIL;
	}
	~Map() { delete_tree(head); delete NIL; }
	size_t size() const { return m_size; }
	void insert(Key key, Value value) {
		if (head == NIL) {
			Node* node = new Node(key, value, Color::Black, NIL, NIL, NIL);
			head = node;
			return;
		}

		Node* node = new Node(key, value, Color::Red, NIL, NIL, NIL);

		Node* parent = nullptr;
		Node* current = head;

		while (current != NIL) {
			parent = current;
			if (key < current->key) current = current->left;
			else current = current->right;
		}

		node->parent = parent;
		if (parent == NIL) head = node;
		else if (parent->key > node->key) parent->left = node;
		else parent->right = node;

		recolor(node);
	}
	void print(Node* node) {
		if (node == NIL) return;

		std::cout << node->key << std::endl;

		print(node->left);
		print(node->right);

	}
	
};