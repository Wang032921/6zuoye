#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// 时间类，24小时制
class Time {
private:
    int h, m;
public:
    Time(int hour = 0, int minute = 0) : h(hour), m(minute) {}

    int totalMin() const {
        return h * 60 + m;
    }
    // 结束晚于开始，返回true；同一天内
    bool laterThan(const Time& other) const {
        return totalMin() > other.totalMin();
    }
    // 相差分钟
    int diffMin(const Time& start) const {
        return totalMin() - start.totalMin();
    }
    void show() const {
        printf("%02d:%02d", h, m);
    }
};

// 座位类型
enum SeatType {
    Standard, Quiet
};

class StudySession {
private:
    int id;
    SeatType type;
    string name;
    Time start;
    Time end;
    bool finished;
    int durMin;
    double fee;
public:
    // 构造：编号、座位类型、开始时间、姓名
    StudySession(int i, SeatType t, Time s, string n)
        : id(i), type(t), start(s), name(n), finished(false), durMin(0), fee(0.0) {}

    int getId() const { return id; }
    string getName() const { return name; }
    void setName(string n) { name = n; }
    bool isFinished() const { return finished; }
    int durationMinutes() const { return durMin; }
    double feeYuan() const { return fee; }

    // finish：合法才结算，重复结算 / 时间不合法返回 false
    bool finish(const Time& endTime) {
        if (finished || !endTime.laterThan(start)) {
            return false;
        }
        finished = true;
        end = endTime;
        durMin = end.diffMin(start);
        int seg = (durMin + 29) / 30; // 向上取整，不足30按一段
        if (type == Standard) {
            fee = seg * 2.0;
        } else {
            fee = seg * 3.0;
        }
        return true;
    }

    void show() const {
        cout << "编号：" << id
             << "｜姓名：" << name
             << "｜座位：" << (type == Standard ? "Standard" : "Quiet");
        cout << "｜开始："; start.show();
        if (finished) {
            cout << "｜结束："; end.show();
            cout << "｜时长(分)：" << durMin
                 << "｜费用：" << fee << " 元\n";
        } else {
            cout << "｜状态：使用中，费用0\n";
        }
    }
};

// 按id查找，返回对象指针；找不到返回 nullptr
StudySession* findById(StudySession arr[], int n, int targetId) {
    for (int i = 0; i < n; ++i) {
        if (arr[i].getId() == targetId) {
            return &arr[i];
        }
    }
    return nullptr;
}

// 批量统计：输出全部记录、已
