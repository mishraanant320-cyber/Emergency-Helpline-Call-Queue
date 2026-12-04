#ifndef P257_HELPLINE_H
#define P257_HELPLINE_H

#include <iostream>
#include <stdexcept>
#include "Call.h"
#include "CallQueue.h"

class Helpline {
private:
    CallQueue<Call> queue_;
    int lastArrivalTime_;

public:
    explicit Helpline(int capacity)
        : queue_(capacity), lastArrivalTime_(-1) {}

    void registerCall(const Call& call) {
        if (call.getCallId() <= 0) {
            throw std::invalid_argument("Call ID must be a positive integer.");
        }

        if (call.getCallerName().empty() || call.getEmergencyType().empty()) {
            throw std::invalid_argument("Caller name and emergency type cannot be empty.");
        }

        if (call.getArrivalTime() < 0) {
            throw std::invalid_argument("Arrival time cannot be negative.");
        }

        // Keep arrival times chronological across all registered calls.
        if (call.getArrivalTime() < lastArrivalTime_) {
            throw std::invalid_argument(
                "Arrival times must be in non-decreasing order."
            );
        }

        queue_.enqueue(call);
        lastArrivalTime_ = call.getArrivalTime();
        std::cout << "\nCall registered successfully.\n";
    }

    void answerCall(int answerTime) {
        if (queue_.isEmpty()) {
            throw std::underflow_error("There are no pending calls to answer.");
        }

        if (answerTime < 0) {
            throw std::invalid_argument("Answer time cannot be negative.");
        }

        // Validate before dequeueing so an invalid time does not lose the call.
        const Call& nextCall = queue_.peek();

        if (answerTime < nextCall.getArrivalTime()) {
            throw std::invalid_argument(
                "Answer time cannot be earlier than the call's arrival time."
            );
        }

        const Call answered = queue_.dequeue();
        const int waitingTime = answerTime - answered.getArrivalTime();

        std::cout << "\n========== CALL ANSWERED ==========\n";
        answered.display();
        std::cout << "Answer time   : " << answerTime << " minutes\n"
                  << "Waiting time  : " << waitingTime << " minutes\n";
        std::cout << "===================================\n";
    }

    void displayCalls() const {
        queue_.display();
    }

    void displayStatus() const {
        std::cout << "\n========== QUEUE STATUS ==========\n"
                  << "Total capacity : " << queue_.getCapacity() << '\n'
                  << "Pending calls  : " << queue_.getSize() << '\n'
                  << "Available slots: "
                  << queue_.getCapacity() - queue_.getSize() << '\n'
                  << "==================================\n";
    }
};
