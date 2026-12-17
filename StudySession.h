#ifndef STUDY_SESSION_H
#define STUDY_SESSION_H

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

// ============================================================
// Time：合法的 24 小时制时刻，内部换算为“从 00:00 起经过的分钟数”
// ============================================================
class Time {
public:
    Time() : minutes_(0), valid_(true) {}                       // 默认 00:00

    Time(int hour, int minute) : minutes_(0), valid_(false) {    // 例如 Time(8, 10) -> 08:10
        if (hour >= 0 && hour < 24 && minute >= 0 && minute < 60) {
            minutes_ = hour * 60 + minute;
            valid_ = true;
        }
    }

    bool isValid() const { return valid_; }
    int getHour() const { return valid_ ? minutes_ / 60 : -1; }
    int getMinute() const { return valid_ ? minutes_ % 60 : -1; }

    // 从当天 00:00 起的分钟数；非法时刻返回 -1
    int toMinutes() const { return valid_ ? minutes_ : -1; }

    std::string toString() const {
        if (!valid_) {
            return "--:--";
        }
        std::ostringstream out;
        out << std::setfill('0') << std::setw(2) << getHour()
            << ':' << std::setw(2) << getMinute();
        return out.str();
    }

    void show() const {
        std::cout << toString();
    }

private:
    int minutes_;
    bool valid_;
};

// ============================================================
// 座位类型与单价（每 30 分钟一段）
// ============================================================
enum class SeatType {
    Standard,   // 标准座：2 元 / 30 分钟
    Quiet       // 安静座：3 元 / 30 分钟
};

inline const char* seatTypeName(SeatType type) {
    switch (type) {
    case SeatType::Standard: return "标准座";
    case SeatType::Quiet:    return "安静座";
    }
    return "未知";
}

inline int unitPriceYuan(SeatType type) {
    switch (type) {
    case SeatType::Standard: return 2;
    case SeatType::Quiet:    return 3;
    }
    return 0;
}

// ============================================================
// StudySession：一条自习室使用记录
//   初始“使用中”，时长与费用均为 0；
//   只有首次以晚于开始时间的合法结束时间调用 finish 才会结算。
// ============================================================
class StudySession {
public:
    StudySession(int id, SeatType type, const Time& start, const std::string& name)
        : id_(id),
          name_(name),
          type_(type),
          start_(start),
          end_(),
          finished_(false),
          durationMinutes_(0),
          feeYuan_(0) {}

    int getId() const { return id_; }

    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }   // 原样保存，包括空格

    SeatType getType() const { return type_; }
    const Time& getStart() const { return start_; }
    const Time& getEnd() const { return end_; }

    bool isFinished() const { return finished_; }
    int durationMinutes() const { return durationMinutes_; }
    int feeYuan() const { return feeYuan_; }

    // 结算：成功返回 true；重复结算、时间非法或不晚于开始时间返回 false 且状态不变
    bool finish(const Time& endTime) {
        if (finished_) {
            return false;
        }
        if (!start_.isValid() || !endTime.isValid()) {
            return false;
        }
        const int endMinutes = endTime.toMinutes();
        const int startMinutes = start_.toMinutes();
        if (endMinutes <= startMinutes) {
            return false;
        }

        const int minutes = endMinutes - startMinutes;
        const int segments = (minutes + 29) / 30;             // 不足 30 分钟按一段
        end_ = endTime;
        durationMinutes_ = minutes;
        feeYuan_ = segments * unitPriceYuan(type_);
        finished_ = true;
        return true;
    }

    std::string toString() const {
        std::ostringstream out;
        out << id_ << " | " << name_ << " | " << seatTypeName(type_) << " | ";
        if (finished_) {
            out << start_.toString() << " - " << end_.toString()
                << " | 已结束 | " << durationMinutes_ << "分钟 | " << feeYuan_ << "元";
        } else {
            out << start_.toString() << " 开始"
                << " | 使用中 | " << durationMinutes_ << "分钟 | " << feeYuan_ << "元";
        }
        return out.str();
    }

    void show() const {
        std::cout << toString() << '\n';
    }

private:
    int id_;
    std::string name_;
    SeatType type_;
    Time start_;
    Time end_;
    bool finished_;
    int durationMinutes_;
    int feeYuan_;
};

// ============================================================
// 三个数组函数：长度由 n 传入，循环条件统一使用 i < n
// ============================================================

// 在前 n 个元素中按编号查找；找到返回该元素的地址 &a[i]，未找到返回 nullptr
inline StudySession* findById(StudySession* a, int n, int id) {
    if (a == nullptr || n <= 0) {
        return nullptr;
    }
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) {
            return &a[i];
        }
    }
    return nullptr;
}

// 统计前 n 条记录中已经结束的数量（只读）
inline int countFinished(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            ++count;
        }
    }
    return count;
}

// 累加前 n 条记录的费用（只读）
inline int totalFee(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < n; ++i) {
        total += a[i].feeYuan();
    }
    return total;
}

#endif // STUDY_SESSION_H
