#ifndef P257_CALL_H
#define P257_CALL_H

#include <iostream>
#include <string>
#include <utility>

class Call {
private:
    int callId_;
    std::string callerName_;
    std::string emergencyType_;
    int arrivalTime_; // Simulated minutes from a common starting point.

public:
    Call(int id, std::string name, std::string type, int arrivalTime)
        : callId_(id),
          callerName_(std::move(name)),
          emergencyType_(std::move(type)),
          arrivalTime_(arrivalTime) {}

    int getCallId() const {
        return callId_;
    }

    const std::string& getCallerName() const {
        return callerName_;
    }

    const std::string& getEmergencyType() const {
        return emergencyType_;
    }

    int getArrivalTime() const {
        return arrivalTime_;
    }

    void display() const {
        std::cout << "Call ID       : " << callId_ << '\n'
                  << "Caller        : " << callerName_ << '\n'
                  << "Emergency type: " << emergencyType_ << '\n'
                  << "Arrival time  : " << arrivalTime_ << " minutes\n";
    }
};
