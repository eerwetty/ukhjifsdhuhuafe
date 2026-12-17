// 自习室计费单 —— 第六章扩展任务（C++17）
// 第 1 部分：按任务书规定演示数据运行（对象数组 + 指针查找 + 批量统计）
// 第 2 部分：任务书第 3 页必做测试 1~11

#include "StudySession.h"

#include <iostream>
#include <string>

namespace {

int gPassed = 0;
int gFailed = 0;

void check(bool ok, const std::string& what) {
    if (ok) {
        ++gPassed;
        std::cout << "  [PASS] " << what << '\n';
    } else {
        ++gFailed;
        std::cout << "  [FAIL] " << what << '\n';
    }
}

void printHeading(const std::string& title) {
    std::cout << "\n----- " << title << " -----\n";
}

// ------------------------------------------------------------
// 规定演示数据：至少 3 条不同编号的记录
// ------------------------------------------------------------
void runDemo() {
    std::cout << "============================================================\n";
    std::cout << "                自习室计费单 · 规定演示数据\n";
    std::cout << "============================================================\n";

    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    // 找到记录后先判断 p 是否为 nullptr，再通过指针 p 结算
    const int settleIds[2] = {101, 202};
    const Time settleEnds[2] = {Time(9, 5), Time(10, 31)};

    for (int k = 0; k < 2; ++k) {
        StudySession* p = findById(records, 3, settleIds[k]);
        if (p == nullptr) {
            std::cout << "未找到编号 " << settleIds[k] << " 的记录。\n";
        } else {
            bool ok = p->finish(settleEnds[k]);
            std::cout << "通过 findById 找到 " << settleIds[k] << " 号记录：p == &records[" << k
                      << "]，p->finish(" << settleEnds[k].toString() << ") 返回 "
                      << (ok ? "true" : "false") << "。\n";
        }
    }

    StudySession* active = findById(records, 3, 303);
    if (active != nullptr) {
        std::cout << "303 号记录仍在使用中（未调用 finish）。\n";
    }

    std::cout << "\n全部记录：\n";
    for (int i = 0; i < 3; ++i) {
        records[i].show();
    }

    const int finished = countFinished(records, 3);
    const int fee = totalFee(records, 3);
    std::cout << "\n已结束数量：" << finished << " 条\n";
    std::cout << "使用中数量：" << (3 - finished) << " 条\n";
    std::cout << "总费用：" << fee << " 元\n";
    std::cout << "预期：已结束 2 条，使用中 1 条，总费用 16 元。\n";
}

// ------------------------------------------------------------
// 必做测试 1~11
// ------------------------------------------------------------

void test01_Time() {
    printHeading("测试1：默认 Time；Time(8,10)");
    Time t0;
    Time t1(8, 10);
    check(t0.isValid() && t0.toString() == "00:00" && t0.toMinutes() == 0,
          "默认 Time 显示 00:00，折算 0 分钟");
    check(t1.isValid() && t1.toString() == "08:10" && t1.toMinutes() == 490,
          "Time(8,10) 显示 08:10，折算 490 分钟");
    std::cout << "  显示：";
    t0.show();
    std::cout << "（0 分钟）；";
    t1.show();
    std::cout << "（" << t1.toMinutes() << " 分钟）\n";
}

void test02_NewRecord() {
    printHeading("测试2：新记录尚未结束");
    StudySession s(101, SeatType::Standard, Time(8, 10), "张同学");
    check(s.isFinished() == false, "isFinished 为 false");
    check(s.durationMinutes() == 0, "时长 durationMinutes 为 0");
    check(s.feeYuan() == 0, "费用 feeYuan 为 0");
    check(s.toString().find("使用中") != std::string::npos, "状态显示为“使用中”");
}

void test03_Fees() {
    printHeading("测试3：标准座 55 分钟；安静座 91 分钟");
    StudySession standard(101, SeatType::Standard, Time(8, 10), "张同学");
    bool okStandard = standard.finish(Time(9, 5));
    check(okStandard, "标准座 08:10-09:05 finish 返回 true");
    check(standard.durationMinutes() == 55, "标准座 55 分钟");
    check(standard.feeYuan() == 4, "标准座 55 分钟：2 段 × 2 元 = 4 元");

    StudySession quiet(202, SeatType::Quiet, Time(9, 0), "李同学");
    bool okQuiet = quiet.finish(Time(10, 31));
    check(okQuiet, "安静座 09:00-10:31 finish 返回 true");
    check(quiet.durationMinutes() == 91, "安静座 91 分钟");
    check(quiet.feeYuan() == 12, "安静座 91 分钟：4 段 × 3 元 = 12 元");
}

void test04_Boundary() {
    printHeading("测试4：标准座 30 分钟；31 分钟");
    StudySession s30(1, SeatType::Standard, Time(8, 0), "甲");
    check(s30.finish(Time(8, 30)), "标准座 30 分钟 finish 返回 true");
    check(s30.durationMinutes() == 30 && s30.feeYuan() == 2, "30 分钟：1 段 × 2 元 = 2 元");

    StudySession s31(2, SeatType::Standard, Time(8, 0), "乙");
    check(s31.finish(Time(8, 31)), "标准座 31 分钟 finish 返回 true");
    check(s31.durationMinutes() == 31 && s31.feeYuan() == 4, "31 分钟：2 段 × 2 元 = 4 元");
}

void test05_InvalidFinish() {
    printHeading("测试5：结束时间等于或早于开始；再给合法时间");
    StudySession s(101, SeatType::Standard, Time(8, 10), "张同学");

    bool equalResult = s.finish(Time(8, 10));
    check(equalResult == false, "结束时间等于开始时间（08:10）：返回 false");
    check(!s.isFinished() && s.durationMinutes() == 0 && s.feeYuan() == 0,
          "第一次失败后：仍为使用中，时长与费用为 0");

    bool earlierResult = s.finish(Time(8, 0));
    check(earlierResult == false, "结束时间早于开始时间（08:00）：返回 false");
    check(!s.isFinished() && s.durationMinutes() == 0 && s.feeYuan() == 0,
          "第二次失败后：状态仍不变，时长与费用为 0");

    bool legalResult = s.finish(Time(8, 40));
    check(legalResult == true, "再给合法结束时间（08:40）：返回 true");
    check(s.isFinished() && s.durationMinutes() == 30 && s.feeYuan() == 2 && s.getEnd().toString() == "08:40",
          "结算成功：已结束，30 分钟，2 元，结束时间 08:40");
}

void test06_RepeatFinish() {
    printHeading("测试6：再次结束已完成的记录");
    StudySession s(101, SeatType::Standard, Time(8, 10), "张同学");
    check(s.finish(Time(9, 5)), "前置：首次以 09:05 结算成功（55 分钟 / 4 元）");

    bool again = s.finish(Time(10, 0));
    check(again == false, "再次调用 finish(10:00) 返回 false");
    check(s.isFinished() && s.durationMinutes() == 55 && s.feeYuan() == 4,
          "原时长 55 分钟、原费用 4 元保持不变");
    check(s.getEnd().toString() == "09:05", "原结束时间 09:05 保持不变");
}

void test07_FindById() {
    printHeading("测试7：查找数组首、末、缺失编号");
    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    StudySession* first = findById(records, 3, 101);
    StudySession* last = findById(records, 3, 303);
    StudySession* missing = findById(records, 3, 999);

    check(first == &records[0], "101（首）：返回对应元素地址 &records[0]");
    check(last == &records[2], "303（末）：返回对应元素地址 &records[2]");
    check(missing == nullptr, "999（缺失）：返回 nullptr");
}

void test08_SettleThroughPointer() {
    printHeading("测试8：通过 101 号记录的指针结算");
    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    StudySession* p = findById(records, 3, 101);
    check(p != nullptr, "findById 返回非空指针 p");
    check(p == &records[0], "p 保存的地址就是 &records[0]");
    check(!records[0].isFinished() && !records[1].isFinished() && !records[2].isFinished(),
          "结算前三条记录均为使用中");

    bool ok = p->finish(Time(9, 5));   // 通过指针结算，而不是直接写 records[0].finish
    check(ok, "p->finish(09:05) 返回 true");
    check(records[0].isFinished() && records[0].durationMinutes() == 55 &&
          records[0].feeYuan() == 4 && records[0].getEnd().toString() == "09:05",
          "records[0] 变为已结束：55 分钟、4 元、结束 09:05");

    check(!records[1].isFinished() && records[1].durationMinutes() == 0 &&
          records[1].feeYuan() == 0 && records[1].getId() == 202 &&
          records[1].getName() == "李同学" && records[1].getStart().toString() == "09:00" &&
          records[1].getType() == SeatType::Quiet && records[1].getEnd().toString() == "00:00",
          "records[1]（202 李同学）保持不变");
    check(!records[2].isFinished() && records[2].durationMinutes() == 0 &&
          records[2].feeYuan() == 0 && records[2].getId() == 303 &&
          records[2].getName() == "Chen Ming" && records[2].getStart().toString() == "10:00" &&
          records[2].getType() == SeatType::Standard && records[2].getEnd().toString() == "00:00",
          "records[2]（303 Chen Ming）保持不变");
}

void test09_Summary() {
    printHeading("测试9：按第 2 页数据汇总；n 为 0");
    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };
    check(records[0].finish(Time(9, 5)) && records[1].finish(Time(10, 31)),
          "前置：101 以 09:05、202 以 10:31 结算，303 保持使用中");

    int finished = countFinished(records, 3);
    int fee = totalFee(records, 3);
    check(finished == 2, "countFinished(records, 3) == 2（已结束 2 条）");
    check(fee == 16, "totalFee(records, 3) == 16（4 + 12 + 0 = 16 元）");
    check(countFinished(records, 0) == 0, "n 为 0：countFinished == 0");
    check(totalFee(records, 0) == 0, "n 为 0：totalFee == 0");
    std::cout << "  汇总：已结束 " << finished << " 条，总费用 " << fee << " 元。\n";
}

void test10_BackupCopy() {
    printHeading("测试10：复制未结束的 101 号记录为 backup");
    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    // 值复制：backup 得到一份当时（尚未结束）的独立副本，不加入原数组
    StudySession backup = records[0];
    check(!backup.isFinished() && backup.getId() == 101 && backup.getName() == "张同学" &&
          backup.getStart().toString() == "08:10",
          "backup 是未结束的 101 号记录副本（101 / 张同学 / 标准座 / 08:10 开始）");
    check(&backup != &records[0], "backup 与 records[0] 地址不同：是两个独立对象");

    bool okOriginal = records[0].finish(Time(9, 5));
    bool okBackup = backup.finish(Time(8, 40));
    check(okOriginal && okBackup, "原记录以 09:05、backup 以 08:40 分别结算成功");

    check(records[0].isFinished() && records[0].durationMinutes() == 55 && records[0].feeYuan() == 4 &&
          records[0].getEnd().toString() == "09:05",
          "原记录 records[0]：55 分钟，4 元，结束 09:05");
    check(backup.isFinished() && backup.durationMinutes() == 30 && backup.feeYuan() == 2 &&
          backup.getEnd().toString() == "08:40",
          "backup：30 分钟，2 元，结束 08:40");

    check(countFinished(records, 3) == 1 && totalFee(records, 3) == 4,
          "backup 不加入原数组：原数组已结束 1 条、总费用 4 元（不含 backup 的 2 元）");
    check(totalFee(records, 3) != 6 && backup.feeYuan() == 2,
          "backup 单独拥有自己的 2 元费用，与原数组汇总互不影响");
}

void test11_NameWithSpace() {
    printHeading("测试11：姓名设为 Chen Ming，再读取和显示");
    StudySession s(101, SeatType::Standard, Time(8, 10), "张同学");
    s.setName("Chen Ming");
    check(s.getName() == "Chen Ming", "getName() 读回完整的 \"Chen Ming\"");
    check(s.getName().size() == 9, "姓名长度为 9 个字符（含中间 1 个空格）");
    check(s.getName().find(' ') == 4, "第 5 个字符（下标 4）的空格被保留");

    std::cout << "  show() 显示：";
    s.show();
    check(s.toString().find("Chen Ming") != std::string::npos, "显示结果包含带空格的完整姓名 Chen Ming");

    StudySession constructed(303, SeatType::Standard, Time(10, 0), "Chen Ming");
    check(constructed.getName() == "Chen Ming", "构造时直接传入 \"Chen Ming\" 同样保留空格");
}

} // namespace

int main() {
    runDemo();

    std::cout << "\n============================================================\n";
    std::cout << "                必做测试 1~11\n";
    std::cout << "============================================================\n";

    test01_Time();
    test02_NewRecord();
    test03_Fees();
    test04_Boundary();
    test05_InvalidFinish();
    test06_RepeatFinish();
    test07_FindById();
    test08_SettleThroughPointer();
    test09_Summary();
    test10_BackupCopy();
    test11_NameWithSpace();

    std::cout << "\n============================================================\n";
    std::cout << "测试汇总：通过 " << gPassed << " 项，失败 " << gFailed << " 项。\n";
    if (gFailed == 0) {
        std::cout << "11 组必做测试全部通过。\n";
    } else {
        std::cout << "存在未通过的检查项，请查看上面的 [FAIL]。\n";
    }
    std::cout << "============================================================\n";
    return gFailed == 0 ? 0 : 1;
}
