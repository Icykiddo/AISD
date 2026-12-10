#include <iostream>
#include <complex>
#include <stdexcept>
#include <cmath>
#include <random>

template <typename T>
struct Node
{
	T data;
	Node* next;
	Node* prev;

	explicit Node(const T& value)
	{
		data = value;
		next = nullptr;
		prev = nullptr;
	}
};

template <typename T>
class LinkedList
{
private:
	Node<T>* head;
	Node<T>* tail;
	size_t size;

	void clear()
	{
		Node<T>* current = head;
		while (current != nullptr)
		{
			Node<T>* next_node = current->next;
			delete current;
			current = next_node;
		}
		head = nullptr;
		tail = nullptr;
		size = 0;
	}

	Node<T>* get_node_art(size_t index) const
	{
		if (index >= size)
		{
			throw std::out_of_range("Index out of range");
		}
		if (index < size / 2)
		{
			Node<T>* current = head;
			for (size_t i = 0; i < index; i++)
			{
				current = current->next;
			}
			return current;
		}
		Node<T>* current = tail;
		for (size_t j = size - 1; j > index; j--)
		{
			current = current->prev;
		}
		return current;
	}

public:
	LinkedList()
	{
		head = nullptr;
		tail = nullptr;
		size = 0;
	}
	LinkedList(const LinkedList<T>& other)
	{
		head = nullptr;
		tail = nullptr;
		size = 0;
		Node<T>* current = other.head;
		while (current != nullptr)
		{
			push_tail(current->data);
			current = current->next;
		}
	}
	LinkedList(size_t count, T min_val, T max_val)
	{
		head = nullptr;
		tail = nullptr;
		size = 0;
		if (min_val > max_val)
		{
			throw std::invalid_argument("min_val cannot be greater than max_val");
		}
		std::random_device rd;
		std::mt19937 gen(rd());

		if constexpr (std::is_integral_v<T>)
		{
			std::uniform_int_distribution<T> dis(min_val, max_val);
			for (size_t i = 0; i < count; i++)
			{
				push_tail(dis(gen));
			}
		}
		else
		{
			std::uniform_real_distribution<T> dis(min_val, max_val);
			for (size_t i = 0; i < count; i++)
			{
				push_tail(dis(gen));
			}
		}
	}
	LinkedList<T>& operator=(const LinkedList<T>& other)
	{
		if (this == &other)
		{
			return *this;
		}
		clear();
		Node<T>* current = other.head;
		while (current != nullptr)
		{
			append_node(current->data);
			current = current->next;
		}
		return *this;
	}
	~LinkedList()
	{
		clear();
	}

	void push_tail(const T& value)
	{
		Node<T>* new_node = new Node<T>(value);
		if (head == nullptr)
		{
			head = tail = new_node;
		}
		else
		{
			tail->next = new_node;
			new_node->prev = tail;
			tail = new_node;
		}
		size++;
	}

	void push_tail(const LinkedList<T>& other)
	{
		size_t count = other.size;
		Node<T>* current = other.head;
		for (size_t i = 0; i < count; i++)
		{
			push_tail(current->data);
			current = current->next;
		}
	}

	void push_head(const T& value)
	{
		Node<T>* new_node = new Node<T>(value);
		if (head == nullptr)
		{
			head = tail = new_node;
		}
		else
		{
			new_node->next = head;
			head->prev = new_node;
			head = new_node;
		}
		size++;
	}

	void push_head(const LinkedList<T>& other)
	{
		size_t count = other.size;
		Node<T>* current = other.tail;
		for (size_t i = 0; i < count; i++)
		{
			push_head(current->data);
			current = current->prev;
		}
	}

	void pop_head()
	{
		if (head == nullptr)
		{
			throw std::out_of_range("Cannot pop_head from an empty list");
		}
		Node<T>* old_head = head;
		head = head->next;
		if (head != nullptr)
		{
			head->prev = nullptr;
		}
		else
		{
			tail = nullptr;
		}
		delete old_head;
		size--;
	}

	void pop_tail()
	{
		if (tail == nullptr)
		{
			throw std::out_of_range("Cannot pop_tail from an empty list");
		}
		Node<T>* old_tail = tail;
		tail = tail->prev;
		if (tail != nullptr)
		{
			tail->next = nullptr;
		}
		else
		{
			head = nullptr;
		}
		delete old_tail;
		size--;
	}

	void delete_node(const T& value)
	{
		Node<T>* current = head;
		while (current != nullptr)
		{
			Node<T>* next_node = current->next;
			if (current->data == value)
			{
				if (current->prev != nullptr)
				{
					current->prev->next = current->next;
				}
				else
				{
					head = current->next;
				}
				if (current->next != nullptr)
				{
					current->next->prev = current->prev;
				}
				else
				{
					tail = current->prev;
				}
				delete current;
				size--;
			}
			current = next_node;
		}
	}

	T& operator[](size_t index)
	{
		return get_node_art(index)->data;
	}

	const T& operator[](size_t index) const
	{
		return get_node_art(index)->data;
	}

	Node<T>* get_head()
	{
		return head;
	}

	const Node<T>* get_head() const
	{
		return head;
	}

	Node<T>* get_tail()
	{
		return tail;
	}

	const Node<T>* get_tail() const
	{
		return tail;
	}

	size_t get_size() const
	{
		return size;
	}

	void set_head(Node<T>* new_head)
	{
		head = new_head;
	}

	void set_tail(Node<T>* new_tail)
	{
		tail = new_tail;
	}
};

template <typename T>
const Node<T>* find_cycle_start(const LinkedList<T>& list)
{
	const Node<T>* slow = list.get_head();
	const Node<T>* fast = list.get_head();
	while (fast != nullptr && fast->next != nullptr)
	{
		slow = slow->next;
		fast = fast->next->next;

		if (slow == fast)
		{
			slow = list.get_head();
			while (slow != fast)
			{
				slow = slow->next;
				fast = fast->next;
			}
			return slow;
		}
	}
	return nullptr;
}

template <typename T>
bool has_cycle(const LinkedList<T>& list)
{
	return find_cycle_start(list) != nullptr;
}

template <typename T>
void break_cycle(LinkedList<T>& list)
{
	const Node<T>* cycle_start = find_cycle_start(list);
	if (cycle_start == nullptr)
	{
		return;
	}
	Node<T>* current = list.get_head();
	while (current != cycle_start)
	{
		current = current->next;
	}
	while (current->next != cycle_start)
	{
		current = current->next;
	}
	current->next = nullptr;
	list.set_tail(current);
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const LinkedList<T>& list)
{
	const Node<T>* head = list.get_head();
	if (head == nullptr)
	{
		out << "[]";
		return out;
	}
	const Node<T>* cycle_start = find_cycle_start(list);
	out << "[";
	if (cycle_start == nullptr)
	{
		const Node<T>* current = head;
		while (current != nullptr)
		{
			out << current->data;
			if (current->next != nullptr)
			{
				out << " <-> ";
			}
			current = current->next;
		}
	}
	else
	{
		const Node<T>* current = head;
		while (current != cycle_start)
		{
			out << current->data << " <-> ";
			current = current->next;
		}
		out << cycle_start->data;
		current = cycle_start->next;
		while (current != cycle_start)
		{
			out << " <-> " << current->data;
			current = current->next;
		}
		out << " -> (cycle back to " << cycle_start->data << ")";
	}
	out << "]";
	return out;
}

int main()
{
	LinkedList<int> list;
	size_t n = 0;

	std::cout << "Enter list size: ";
	std::cin >> n;
	std::cout << "Enter " << n << " values: ";
	for (size_t i = 0; i < n; i++)
	{
		int val = 0; 
		std::cin >> val;
		list.push_tail(val);
	}
	std::cout << "Original list: " << list << std::endl;
	std::cout << "Has cycle (before): " << (has_cycle(list) ? "yes" : "no") << std::endl;
	if (list.get_size() > 0)
	{
		size_t idx = 0;
		std::cout << "Connect tail to index (0.." << list.get_size() - 1 << "): ";
		std::cin >> idx;
		if (idx < list.get_size())
		{
			Node<int>* target = list.get_head();
			for (size_t i = 0; i < idx; i++)
			{
				target = target->next;
			}
			list.get_tail()->next = target;
			std::cout << "Has cycle (after): " << (has_cycle(list) ? "yes" : "no") << std::endl;
			std::cout << "Cyclic print: " << list << std::endl;

			break_cycle(list);
		}
	}
	return 0;
}