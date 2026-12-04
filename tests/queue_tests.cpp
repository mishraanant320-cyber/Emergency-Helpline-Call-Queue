#include <iostream>
#include <stdexcept>
#include <string>

#include "Call.h"
#include "CallQueue.h"

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error("TEST FAILED: " + message);
    }
}

int main() {
    try {
        CallQueue<Call> queue(3);

        const Call a(101, "Asha", "Medical", 5);
        const Call b(102, "Ravi", "Fire", 7);
        const Call c(103, "Mina", "Police", 9);
        const Call d(104, "Dev", "Accident", 11);

        // Empty state
        require(queue.isEmpty(), "new queue should be empty");

        // Fill queue and test capacity
        queue.enqueue(a);
        queue.enqueue(b);
        queue.enqueue(c);
        require(queue.isFull(), "queue should be full after 3 inserts");
        require(queue.getSize() == 3, "size should be 3");

        // Overflow
        bool overflowCaught = false;
        try {
            queue.enqueue(d);
        } catch (const std::overflow_error&) {
            overflowCaught = true;
        }
        require(overflowCaught, "enqueue on full queue should throw overflow_error");

        // FIFO
        Call first = queue.dequeue();
        require(first.getCallId() == 101, "first dequeued item should be A");

        // Wraparound: rear wraps to index 0 after removing one item.
        queue.enqueue(d);
        require(queue.getSize() == 3, "size should return to 3 after wraparound");
        require(queue.peek().getCallId() == 102, "front should now be B");

        Call second = queue.dequeue();
        Call third = queue.dequeue();
        Call fourth = queue.dequeue();

        require(second.getCallId() == 102, "second dequeued item should be B");
        require(third.getCallId() == 103, "third dequeued item should be C");
        require(fourth.getCallId() == 104, "fourth dequeued item should be D");
        require(queue.isEmpty(), "queue should be empty after removing all items");

        // Underflow
        bool underflowCaught = false;
        try {
            queue.dequeue();
        } catch (const std::underflow_error&) {
            underflowCaught = true;
        }
        require(underflowCaught, "dequeue on empty queue should throw underflow_error");

        // Invalid capacity
        bool invalidCapacityCaught = false;
        try {
            CallQueue<Call> invalidQueue(0);
        } catch (const std::invalid_argument&) {
            invalidCapacityCaught = true;
        }
        require(invalidCapacityCaught, "zero capacity should throw invalid_argument");

        std::cout << "PASS: initial empty state\n"
                  << "PASS: enqueue and capacity\n"
                  << "PASS: overflow exception\n"
                  << "PASS: FIFO order\n"
                  << "PASS: circular wraparound\n"
                  << "PASS: underflow exception\n"
                  << "PASS: invalid capacity\n\n"
                  << "ALL TESTS PASSED.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}