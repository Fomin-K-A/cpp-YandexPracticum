#include <queue>

class EventCounter {
public:
    EventCounter(const int interval, const int initial_time = 0):
        interval_(interval),
        current_time_(initial_time)
    {
    }

    void UpdateTime(const int time) {
        if (time < 0 && time < current_time_) {
            return;
        }
        current_time_ = time;
        int left = current_time_ - interval_;
        while (!events_.empty()) {
            int tmp = events_.front();
            if (tmp >= left) {
                return;
            }
            events_.pop();
        }
    }

    void OnEvent() {
        events_.push(current_time_);
    }

    size_t EventsInInterval() const {
        return events_.size();
    }

private:
    const int interval_;
    int current_time_;
    std::queue<int> events_;
};