#include <array>
#include <iostream>

class order
{
public:
    bool operator==(order odr) {}
};

class array_queue
{
private:
    std::array<order, 20> q;
    order *head_ptr;
    order *tail_ptr;

public:
    array_queue()
    {
        head_ptr = q.begin();
        tail_ptr = q.begin();
    }
    void add_order(order added_order)
    {
        if (tail_ptr == q.end())
        {
            std::cout << "Order is full!" << std::endl;
            return;
        }
        *tail_ptr = added_order;
        ++tail_ptr;
    }
    void process_order()
    {
        if (isempty())
        {
            std::cout << "Order is empty!" << std::endl;
            return;
        }
        ++head_ptr;
    }
    order peek()
    {
        if (isempty())
        {
            std::cout << "Order is empty!" << std::endl;
            return *head_ptr;
        }
        return *head_ptr;
    }
    void cancel_order(order cancel)
    {
        order *write_ptr = head_ptr;

        for (order *read_ptr = head_ptr; read_ptr != tail_ptr; ++read_ptr)
        {
            if (*read_ptr != cancel)
            {
                *write_ptr = *read_ptr;
                ++write_ptr;
            }
        }

        tail_ptr = write_ptr; 
    }
    bool isempty()
    {
        return head_ptr == tail_ptr;
    }
};

class node
{
public:
    order data;
    node *next;

    node(const order &o) : data(o), next(nullptr) {}
};

class linked_queue
{
private:
    node *head_ptr;
    node *tail_ptr;

public:
    linked_queue() : head_ptr(nullptr), tail_ptr(nullptr) {}

    void add_order(const order &added_order)
    {
        node *new_node = new node(added_order);
        if (tail_ptr == nullptr)
        {
            head_ptr = tail_ptr = new_node;
        }
        else
        {
            tail_ptr->next = new_node;
            tail_ptr = new_node;
        }
    }

    void process_order()
    {
        if (head_ptr == nullptr)
        {
            std::cout << "No order to process.\n";
            return;
        }
        node *temp = head_ptr;
        head_ptr = head_ptr->next;
        delete temp;
        if (head_ptr == nullptr)
        {
            tail_ptr = nullptr;
        }
    }

    order peek() const
    {
        if (head_ptr == nullptr)
        {
            throw std::runtime_error("Queue is empty.");
        }
        return head_ptr->data;
    }

    void cancel_order(const order &cancel)
    {
        node *current = head_ptr;
        node *prev = nullptr;

        while (current != nullptr)
        {
            if (current->data == cancel)
            {
                if (current == head_ptr)
                {
                    head_ptr = head_ptr->next;
                    if (head_ptr == nullptr)
                        tail_ptr = nullptr;
                    delete current;
                    return;
                }
                else
                {
                    prev->next = current->next;
                    if (current == tail_ptr)
                    {
                        tail_ptr = prev;
                    }
                    delete current;
                    return;
                }
            }
            prev = current;
            current = current->next;
        }

        std::cout << "Order not found.\n";
    }

    bool isempty() const
    {
        return head_ptr == nullptr;
    }
};