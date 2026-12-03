#ifndef P257_CALL_QUEUE_H
#define P257_CALL_QUEUE_H

#include <iostream>
#include <optional>
#include <stdexcept>
#include <utility>

template <typename T>
class CallQueue {
private:
    std::optional<T>* data_;
    int capacity_;
    int front_;
    int rear_;
    int count_;

public:
    explicit CallQueue(int capacity)
        : data_(nullptr),
          capacity_(capacity),
          front_(0),
          rear_(-1),
          count_(0) {
        if (capacity_ <= 0) {
            throw std::invalid_argument("Queue capacity must be greater than zero.");
        }

        data_ = new std::optional<T>[capacity_];
    }

    // A queue owns its array. Disallow copying to prevent double deletion.
    CallQueue(const CallQueue&) = delete;
    CallQueue& operator=(const CallQueue&) = delete;

    ~CallQueue() {
        delete[] data_;
    }

    bool isEmpty() const {
        return count_ == 0;
    }

    bool isFull() const {
        return count_ == capacity_;
    }

    int getSize() const {
        return count_;
    }

    int getCapacity() const {
        return capacity_;
    }

    void enqueue(const T& value) {
        if (isFull()) {
            throw std::overflow_error("Queue is full. Cannot accept another call.");
        }

        rear_ = (rear_ + 1) % capacity_;
        data_[rear_].emplace(value);
        ++count_;
    }

    T dequeue() {
        if (isEmpty()) {
            throw std::underflow_error("Queue is empty. There is no call to answer.");
        }

        T value = std::move(*data_[front_]);
        data_[front_].reset();

        front_ = (front_ + 1) % capacity_;
        --count_;

        if (count_ == 0) {
            front_ = 0;
            rear_ = -1;
        }

        return value;
    }

    const T& peek() const {
        if (isEmpty()) {
            throw std::underflow_error("Queue is empty. There is no next call.");
        }

        return *data_[front_];
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "\nNo pending calls. The queue is empty.\n";
            return;
        }

        std::cout << "\n========== CIRCULAR QUEUE TRACE ==========\n";
        std::cout << "Capacity: " << capacity_
                  << " | Size: " << count_
                  << " | Front index: " << front_
                  << " | Rear index: " << rear_ << '\n';

        for (int i = 0; i < count_; ++i) {
            const int index = (front_ + i) % capacity_;
            std::cout << "\nQueue position/index: " << index << '\n';
            data_[index]->display();
            std::cout << "------------------------------------------\n";
        }

        std::cout << "==========================================\n";
    }
};
