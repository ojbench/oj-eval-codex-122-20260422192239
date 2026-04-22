// Implementation for ACMOJ Problem 2994 - Memo
// This header defines CustomNotifyLateEvent::GetNotification and the Memo class.

#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

#include "event.h"

// Implement the CustomNotifyLateEvent notification per spec:
// 1) Call base NotifyLateEvent::GetNotification(n)
// 2) Call generator_ to get custom text
// 3) Concatenate the two parts
inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  std::string base = NotifyLateEvent::GetNotification(n);
  std::string extra = generator_(n);
  return base + extra;
}

class Memo {
 public:
  Memo() = delete;

  // Construct with total duration (simulate hours 1..duration)
  explicit Memo(int duration) : duration_(duration), current_hour_(0) {
    if (duration_ < 0) {
      throw std::runtime_error("Invalid duration");
    }
  }

  ~Memo() = default; // Memo does not own events (as per sample usage)

  // Add an event pointer; Memo does not take ownership
  void AddEvent(const Event *event) { events_.push_back(event); }

  // Advance one hour and emit notifications for relevant events
  void Tick() {
    if (current_hour_ >= duration_) {
      return;
    }
    ++current_hour_;

    for (const Event *e : events_) {
      if (!e || e->IsComplete()) {
        continue;
      }

      // Handle NotifyBeforeEvent first (it also fires at deadline)
      if (auto nb = dynamic_cast<const NotifyBeforeEvent *>(e)) {
        int deadline = nb->GetDeadline();
        int notify_time = nb->GetNotifyTime();
        // Pre-notify at (deadline - notify_time + 1)
        if (current_hour_ == deadline - notify_time + 1) {
          std::cout << nb->GetNotification(0) << std::endl;
          continue;
        }
        if (current_hour_ == deadline) {
          std::cout << nb->GetNotification(1) << std::endl;
          continue;
        }
        continue;
      }

      // Handle CustomNotifyLateEvent / NotifyLateEvent
      if (auto nl = dynamic_cast<const NotifyLateEvent *>(e)) {
        int deadline = nl->GetDeadline();
        int freq = nl->GetFrequency();
        if (current_hour_ == deadline) {
          std::cout << nl->GetNotification(0) << std::endl;
          continue;
        }
        if (current_hour_ > deadline && freq > 0) {
          int delta = current_hour_ - deadline;
          if (delta % freq == 0) {
            int n = delta / freq; // n-th late notification
            std::cout << nl->GetNotification(n) << std::endl;
            continue;
          }
        }
        continue;
      }

      // Handle NormalEvent (single notification at deadline)
      if (auto ne = dynamic_cast<const NormalEvent *>(e)) {
        if (current_hour_ == ne->GetDeadline()) {
          std::cout << ne->GetNotification(0) << std::endl;
        }
        continue;
      }

      // Unknown event type; no action
    }
  }

 private:
  int duration_;
  int current_hour_;
  std::vector<const Event *> events_;
};

#endif // SRC_HPP
