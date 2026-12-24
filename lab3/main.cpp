#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct stats
{
    size_t comparison_count = 0;
    size_t copy_count = 0;
};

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

public:
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    LinkedList(const LinkedList& other)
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

    LinkedList& operator=(const LinkedList& other)
    {
        if (this != &other)
        {
            clear();
            Node<T>* current = other.head;
            while (current != nullptr)
            {
                push_tail(current->data);
                current = current->next;
            }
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
        if (tail == nullptr)
        {
            head = new_node;
            tail = new_node;
        }
        else 
        {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        size++;
    }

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

    Node<T>* get_head() const
    {
        return head;
    }

    size_t get_size() const
    {
        return size;
    }
};

stats bubble_sort(LinkedList<int>& list)
{
    stats result;
    if (list.get_size() < 2)
    {
        return result;
    }

    Node<int>* end_node = nullptr;
    bool swapped = true;

    while (swapped)
    {
        swapped = false;
        Node<int>* current = list.get_head();

        while (current->next != end_node)
        {
            result.comparison_count++;
            if (current->next->data < current->data)
            {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                result.copy_count += 3;
                swapped = true;
            }
            current = current->next;
        }
        end_node = current;
    }

    return result;
}

stats bubble_sort(std::vector<int>& data)
{
    LinkedList<int> list;
    for (size_t i = 0; i < data.size(); i++)
    {
        list.push_tail(data[i]);
    }

    stats result = bubble_sort(list);

    Node<int>* current = list.get_head();
    for (size_t i = 0; i < data.size() && current != nullptr; i++)
    {
        data[i] = current->data;
        current = current->next;
    }

    return result;
}

stats shell_sort(std::vector<int>& data)
{
    stats result;
    const size_t n = data.size();
    if (n < 2)
    {
        return result;
    }

    size_t gap = 1;
    while (gap < n / 3)
    {
        gap = 3 * gap + 1;
    }

    while (gap >= 1)
    {
        for (size_t i = gap; i < n; i++)
        {
            result.comparison_count++;
            if (data[i] < data[i - gap])
            {
                int temp = data[i];
                data[i] = data[i - gap];
                result.copy_count += 2;

                size_t j = i - gap;
                while (j >= gap)
                {
                    result.comparison_count++;
                    if (temp < data[j - gap])
                    {
                        data[j] = data[j - gap];
                        result.copy_count++;
                        j -= gap;
                    }
                    else
                    {
                        break;
                    }
                }
                data[j] = temp;
                result.copy_count++;
            }
        }
        gap /= 3;
    }

    return result;
}

void sift_down(std::vector<int>& data, size_t heap_size, size_t root, stats& result)
{
    while (true)
    {
        size_t largest = root;
        size_t left = 2 * root + 1;
        size_t right = 2 * root + 2;

        if (left < heap_size)
        {
            result.comparison_count++;
            if (data[largest] < data[left])
            {
                largest = left;
            }
        }

        if (right < heap_size)
        {
            result.comparison_count++;
            if (data[largest] < data[right])
            {
                largest = right;
            }
        }

        if (largest == root)
        {
            break;
        }

        int temp = data[root];
        data[root] = data[largest];
        data[largest] = temp;
        result.copy_count += 3;

        root = largest;
    }
}

stats heap_sort(std::vector<int>& data)
{
    stats result;
    const size_t n = data.size();
    if (n < 2)
    {
        return result;
    }

    for (size_t i = n / 2; i > 0; i--)
    {
        sift_down(data, n, i - 1, result);
    }

    for (size_t i = n - 1; i > 0; i--)
    {
        int temp = data[0];
        data[0] = data[i];
        data[i] = temp;
        result.copy_count += 3;

        sift_down(data, i, 0, result);
    }

    return result;
}

// Генераторы тестовых наборов данных
std::vector<int> generate_random_vector(size_t size, unsigned int seed)
{
    std::vector<int> data(size);
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(-100000, 100000);
    for (size_t i = 0; i < size; i++) {
        data[i] = distribution(generator);
    }
    return data;
}

std::vector<int> generate_sorted_vector(size_t size)
{
    std::vector<int> data(size);
    for (size_t i = 0; i < size; i++)
    {
        data[i] = static_cast<int>(i);
    }
    return data;
}

std::vector<int> generate_reversed_vector(size_t size)
{
    std::vector<int> data(size);
    for (size_t i = 0; i < size; i++)
    {
        data[i] = static_cast<int>(size - 1 - i);
    }
    return data;
}

// Замер статистики по всем требуемым длинам с экспортом в CSV
void run_benchmark(const std::string& sort_name,
    const std::string& filename,
    stats(*sort_fn)(std::vector<int>&),
    const std::vector<size_t>& sizes,
    size_t random_trials,
    unsigned int base_seed)
{
    std::ofstream out(filename);
    if (!out.is_open())
    {
        std::cout << "Failed to open file: " << filename << std::endl;
        return;
    }

    out << "size,avg_comparisons,avg_copies,"
        << "sorted_comparisons,sorted_copies,"
        << "reversed_comparisons,reversed_copies\n";

    std::cout << "\n=== Benchmark: " << sort_name << " ===\n";
    std::cout << std::fixed << std::setprecision(1);
    out << std::fixed << std::setprecision(2);

    for (size_t s_idx = 0; s_idx < sizes.size(); s_idx++)
    {
        const size_t n = sizes[s_idx];

        uint64_t total_comp = 0;
        uint64_t total_copy = 0;
        for (size_t trial = 0; trial < random_trials; trial++)
        {
            unsigned int trial_seed = base_seed + static_cast<unsigned int>(n) * 1000u + static_cast<unsigned int>(trial);
            std::vector<int> random_data = generate_random_vector(n, trial_seed);
            stats current_stats = sort_fn(random_data);
            total_comp += current_stats.comparison_count;
            total_copy += current_stats.copy_count;
        }

        double avg_comp = static_cast<double>(total_comp) / static_cast<double>(random_trials);
        double avg_copy = static_cast<double>(total_copy) / static_cast<double>(random_trials);

        std::vector<int> sorted_data = generate_sorted_vector(n);
        stats sorted_stats = sort_fn(sorted_data);

        std::vector<int> reversed_data = generate_reversed_vector(n);
        stats reversed_stats = sort_fn(reversed_data);

        out << n << "," << avg_comp << "," << avg_copy << ","
            << sorted_stats.comparison_count << "," << sorted_stats.copy_count << ","
            << reversed_stats.comparison_count << "," << reversed_stats.copy_count << "\n";

        std::cout << "N = " << std::setw(5) << n
            << " | avg cmp: " << std::setw(12) << avg_comp
            << " | avg cpy: " << std::setw(12) << avg_copy
            << " | sorted cmp: " << std::setw(8) << sorted_stats.comparison_count
            << " | rev cmp: " << std::setw(12) << reversed_stats.comparison_count
            << std::endl;
    }

    std::cout << "Saved to " << filename << std::endl;
}

int main()
{
    const std::vector<size_t> sizes = {
        1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000
    };
    const size_t random_trials = 100;
    const unsigned int base_seed = 42;

    run_benchmark("Shell Sort", "shell_sort.csv", shell_sort, sizes, random_trials, base_seed);
    run_benchmark("Heap Sort", "heap_sort.csv", heap_sort, sizes, random_trials, base_seed);
    run_benchmark("Bubble Sort (Linked List)", "bubble_sort.csv", bubble_sort, sizes, random_trials, base_seed);

    return 0;
}
