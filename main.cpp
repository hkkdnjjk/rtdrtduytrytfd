#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Time {
private:
    int h;
    int m;

public:
    Time() : h(0), m(0) {}
    Time(int hh, int mm) : h(hh), m(mm) {}

    int minutes() const {
        return h * 60 + m;
    }

    string str() const {
        string s;
        if (h < 10) s += "0";
        s += to_string(h);
        s += ":";
        if (m < 10) s += "0";
        s += to_string(m);
        return s;
    }

    void show() const {
        cout << str();
    }
};

class StudySession {
private:
    int id;
    string name;
    string seatType;
    Time start;
    Time end;
    bool finished;
    int duration;
    int fee;

    int unitPrice() const {
        return (seatType == "Quiet") ? 3 : 2;
    }

public:
    StudySession(int id_, const string& seatType_, const Time& start_, const string& name_)
        : id(id_), name(name_), seatType(seatType_), start(start_), end(start_),
        finished(false), duration(0), fee(0) {
    }

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    void setName(const string& newName) {
        name = newName;
    }

    bool finish(const Time& endTime) {
        if (finished) {
            return false;
        }
        if (endTime.minutes() <= start.minutes()) {
            return false;
        }

        end = endTime;
        duration = end.minutes() - start.minutes();
        int segments = (duration + 29) / 30; // 不足30分钟按一段
        fee = segments * unitPrice();
        finished = true;
        return true;
    }

    bool isFinished() const {
        return finished;
    }

    int durationMinutes() const {
        return duration;
    }

    int feeYuan() const {
        return fee;
    }

    Time getEnd() const {
        return end;
    }

    void show() const {
        cout << id << " | " << name << " | " << seatType << " | "
            << start.str() << "-";
        if (finished) {
            cout << end.str();
        }
        else {
            cout << "使用中";
        }
        cout << " | " << duration << "分钟 | " << fee << "元 | "
            << (finished ? "已结束" : "使用中") << "\n";
    }
};

// 按编号查找，返回数组元素地址；未找到返回 nullptr
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) {
            return &a[i];
        }
    }
    return nullptr;
}

// 统计已结束记录数量，不修改记录
int countFinished(const StudySession* a, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            ++count;
        }
    }
    return count;
}

// 累加前 n 条记录费用，不修改记录
int totalFee(const StudySession* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i].feeYuan();
    }
    return sum;
}

int gPass = 0;
int gFail = 0;

void check(bool condition, const string& message) {
    if (condition) {
        cout << "[PASS] " << message << "\n";
        ++gPass;
    }
    else {
        cout << "[FAIL] " << message << "\n";
        ++gFail;
    }
}

void runDemo() {
    cout << "\n=== 规定演示数据 ===\n";

    StudySession records[3] = {
        StudySession(101, "Standard", Time(8, 10), "张同学"),
        StudySession(202, "Quiet", Time(9, 0), "李同学"),
        StudySession(303, "Standard", Time(10, 0), "Chen Ming")
    };

    StudySession* p101 = findById(records, 3, 101);
    if (p101 != nullptr) {
        p101->finish(Time(9, 5));
    }

    StudySession* p202 = findById(records, 3, 202);
    if (p202 != nullptr) {
        p202->finish(Time(10, 31));
    }

    // 303 保持使用中
    for (int i = 0; i < 3; ++i) {
        records[i].show();
    }

    int finishedCount = countFinished(records, 3);
    cout << "已结束: " << finishedCount << " 条，使用中: "
        << (3 - finishedCount) << " 条，总费用: "
        << totalFee(records, 3) << " 元\n";

    StudySession* p303 = findById(records, 3, 303);
    StudySession* p999 = findById(records, 3, 999);
    cout << "查找303: " << (p303 != nullptr ? "找到" : "nullptr")
        << "，查找999: " << (p999 != nullptr ? "找到" : "nullptr") << "\n";
}

void runTests() {
    cout << "\n=== 必做测试 ===\n";

    // 测试1
    Time t0;
    Time t1(8, 10);
    check(t0.minutes() == 0 && t1.minutes() == 490,
        "测试1 Time默认00:00/0分钟，Time(8,10)=490分钟");

    // 测试2
    StudySession s2(1, "Standard", Time(10, 0), "测试");
    check(!s2.isFinished() && s2.durationMinutes() == 0 && s2.feeYuan() == 0,
        "测试2 新记录尚未结束，时长和费用为0");

    // 测试3
    StudySession s3a(1, "Standard", Time(8, 10), "A");
    s3a.finish(Time(9, 5));
    StudySession s3b(2, "Quiet", Time(9, 0), "B");
    s3b.finish(Time(10, 31));
    check(s3a.durationMinutes() == 55 && s3a.feeYuan() == 4 &&
        s3b.durationMinutes() == 91 && s3b.feeYuan() == 12,
        "测试3 标准座55分钟=4元，安静座91分钟=12元");

    // 测试4
    StudySession s4a(1, "Standard", Time(8, 0), "C");
    s4a.finish(Time(8, 30));
    StudySession s4b(1, "Standard", Time(8, 0), "D");
    s4b.finish(Time(8, 31));
    check(s4a.feeYuan() == 2 && s4b.feeYuan() == 4,
        "测试4 标准座30分钟=2元，31分钟=4元");

    // 测试5
    StudySession s5(1, "Standard", Time(8, 10), "E");
    bool r1 = s5.finish(Time(8, 10));
    bool r2 = s5.finish(Time(8, 0));
    bool r3 = s5.finish(Time(9, 5));
    check(!r1 && !r2 && r3 && s5.isFinished() &&
        s5.durationMinutes() == 55 && s5.feeYuan() == 4,
        "测试5 结束时间等于/早于开始返回false，合法结束返回true");

    // 测试6
    StudySession s6(1, "Standard", Time(8, 10), "F");
    s6.finish(Time(9, 5));
    int oldDuration = s6.durationMinutes();
    int oldFee = s6.feeYuan();
    Time oldEnd = s6.getEnd();
    bool r6 = s6.finish(Time(10, 0));
    check(!r6 && s6.durationMinutes() == oldDuration &&
        s6.feeYuan() == oldFee &&
        s6.getEnd().minutes() == oldEnd.minutes(),
        "测试6 再次结束已完成记录返回false，原费用和结束时间不变");

    // 测试7
    StudySession arr7[3] = {
        StudySession(101, "Standard", Time(8, 10), "张同学"),
        StudySession(202, "Quiet", Time(9, 0), "李同学"),
        StudySession(303, "Standard", Time(10, 0), "Chen Ming")
    };
    StudySession* p101 = findById(arr7, 3, 101);
    StudySession* p303 = findById(arr7, 3, 303);
    StudySession* p999 = findById(arr7, 3, 999);
    check(p101 == &arr7[0] && p303 == &arr7[2] && p999 == nullptr,
        "测试7 查找首、末、缺失编号");

    // 测试8
    StudySession arr8[3] = {
        StudySession(101, "Standard", Time(8, 10), "张同学"),
        StudySession(202, "Quiet", Time(9, 0), "李同学"),
        StudySession(303, "Standard", Time(10, 0), "Chen Ming")
    };
    StudySession* p8 = findById(arr8, 3, 101);
    bool ok8 = (p8 != nullptr) && p8->finish(Time(9, 5));
    check(ok8 && arr8[0].isFinished() &&
        arr8[0].durationMinutes() == 55 &&
        !arr8[1].isFinished() && !arr8[2].isFinished(),
        "测试8 通过101号指针结算，records[0]变化，其余不变");

    // 测试9
    StudySession demo[3] = {
        StudySession(101, "Standard", Time(8, 10), "张同学"),
        StudySession(202, "Quiet", Time(9, 0), "李同学"),
        StudySession(303, "Standard", Time(10, 0), "Chen Ming")
    };
    demo[0].finish(Time(9, 5));
    demo[1].finish(Time(10, 31));
    check(countFinished(demo, 3) == 2 && totalFee(demo, 3) == 16,
        "测试9 演示数据汇总：已结束2条、总费用16元");
    check(countFinished(demo, 0) == 0 && totalFee(demo, 0) == 0,
        "测试9 n为0时两项均0");

    // 测试10
    StudySession orig(101, "Standard", Time(8, 10), "张同学");
    StudySession backup = orig;
    orig.finish(Time(9, 5));
    backup.finish(Time(8, 40));
    check(orig.durationMinutes() == 55 && orig.feeYuan() == 4 &&
        backup.durationMinutes() == 30 && backup.feeYuan() == 2,
        "测试10 backup独立复制：原记录4元，backup2元");
    StudySession one[1] = { orig };
    check(totalFee(one, 1) == 4 && countFinished(one, 1) == 1,
        "测试10 backup不加入原数组汇总");

    // 测试11
    StudySession s11(1, "Standard", Time(10, 0), "");
    s11.setName("Chen Ming");
    check(s11.getName() == "Chen Ming",
        "测试11 姓名设为Chen Ming，空格保留");
    s11.show();
}

// 拓展 A：vector 容器
void extendVector() {
    cout << "\n=== 拓展A vector ===\n";

    vector<StudySession> v;
    v.push_back(StudySession(101, "Standard", Time(8, 10), "张同学"));
    v.push_back(StudySession(202, "Quiet", Time(9, 0), "李同学"));
    v.push_back(StudySession(303, "Standard", Time(10, 0), "Chen Ming"));
    v.push_back(StudySession(404, "Quiet", Time(11, 0), "Wang Xiao")); // 第4条

    StudySession* p = findById(v.data(), static_cast<int>(v.size()), 101);
    if (p != nullptr) p->finish(Time(9, 5));

    p = findById(v.data(), static_cast<int>(v.size()), 202);
    if (p != nullptr) p->finish(Time(10, 31));

    p = findById(v.data(), static_cast<int>(v.size()), 404);
    if (p != nullptr) p->finish(Time(11, 45));

    for (const auto& s : v) {
        s.show();
    }

    cout << "vector汇总：已结束 "
        << countFinished(v.data(), static_cast<int>(v.size()))
        << " 条，总费用 "
        << totalFee(v.data(), static_cast<int>(v.size())) << " 元\n";

    StudySession* p404 = findById(v.data(), static_cast<int>(v.size()), 404);
    if (p404 != nullptr) {
        cout << "新增后查找404：找到 id=" << p404->getId()
            << "，地址=" << p404 << "\n";
    }
}

int main() {
    runDemo();
    runTests();
    extendVector();

    cout << "\n测试摘要：PASS=" << gPass << "，FAIL=" << gFail << "\n";
    return (gFail == 0) ? 0 : 1;
}