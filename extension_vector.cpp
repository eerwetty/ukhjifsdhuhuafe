// 自习室计费单 —— 拓展 A · vector
// 把记录容器改成 std::vector<StudySession>：
//   1) 用 push_back 放入原 3 条记录，再 push_back 增加第 4 条记录；
//   2) 所有新增完成之后，才用 findById 查找并取得元素地址；
//   3) 显示全部记录并统计已结束数量、使用中数量、总费用。

#include "StudySession.h"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::cout << "============================================================\n";
    std::cout << "        拓展 A · vector<StudySession> 容器\n";
    std::cout << "============================================================\n";

    std::vector<StudySession> records;

    // 原规定演示数据
    records.push_back(StudySession(101, SeatType::Standard, Time(8, 10), "张同学"));
    records.push_back(StudySession(202, SeatType::Quiet,    Time(9, 0),  "李同学"));
    records.push_back(StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming"));

    // 新增第 4 条记录
    records.push_back(StudySession(404, SeatType::Quiet,    Time(11, 0), "王芳"));
    std::cout << "push_back 新增第 4 条记录：404 / 王芳 / 安静座 / 11:00 开始。\n";
    std::cout << "push_back 全部完成后的记录数：" << records.size() << "\n\n";

    // 新增全部完成后，再查找元素并取得元素地址。
    // vector 的元素在内存中连续存放：records.data() 等价于数组首地址，可以作为 a 传入。
    const int n = static_cast<int>(records.size());

    struct SettlePlan {
        int id;
        int hour;
        int minute;
    };
    const SettlePlan plans[] = {
        {101, 9, 5},     // 标准座：55 分钟 -> 4 元
        {202, 10, 31},   // 安静座：91 分钟 -> 12 元
        {404, 12, 5}     // 安静座：65 分钟 -> 3 段 × 3 元 = 9 元
    };

    for (const SettlePlan& plan : plans) {
        StudySession* p = findById(records.data(), n, plan.id);
        if (p == nullptr) {
            std::cout << "未找到编号 " << plan.id << " 的记录。\n";
        } else {
            bool ok = p->finish(Time(plan.hour, plan.minute));
            std::cout << "通过元素地址结算 " << plan.id << " 号：p->finish("
                      << Time(plan.hour, plan.minute).toString() << ") 返回 "
                      << (ok ? "true" : "false") << "。\n";
        }
    }
    std::cout << "303 号保持使用中。\n\n";

    std::cout << "全部记录（共 " << n << " 条）：\n";
    for (const StudySession& record : records) {
        record.show();
    }

    const int finished = countFinished(records.data(), n);
    const int fee = totalFee(records.data(), n);
    std::cout << "\n已结束数量：" << finished << " 条\n";
    std::cout << "使用中数量：" << (n - finished) << " 条\n";
    std::cout << "总费用：" << fee << " 元\n";
    std::cout << "（预期：已结束 3 条，使用中 1 条，总费用 4 + 12 + 0 + 9 = 25 元）\n\n";

    // 新增完成后再查找、取得元素地址
    StudySession* target = findById(records.data(), n, 202);
    StudySession* fourth = findById(records.data(), n, 404);
    if (target != nullptr) {
        std::cout << "新增完成后查找 202：返回的是 &records[1] 吗？"
                  << (target == &records[1] ? "是" : "否") << "\n";
        std::cout << "该地址相对 vector 起始地址的元素偏移："
                  << (target - records.data()) << "\n";
    } else {
        std::cout << "未找到 202。\n";
    }
    if (fourth != nullptr) {
        std::cout << "新增完成后查找 404：返回的是 &records[3] 吗？"
                  << (fourth == &records[3] ? "是" : "否") << "\n";
    } else {
        std::cout << "未找到 404。\n";
    }

    std::cout << "\n说明：push_back 可能引起 vector 重新分配内存，使之前取得的元素地址失效；\n";
    std::cout << "      因此本程序等所有 push_back 完成后，再调用 findById 取得并使用元素地址。\n";

    const bool summaryOk = (n == 4) && (finished == 3) && (fee == 25) &&
                           (target == &records[1]) && (fourth == &records[3]);
    std::cout << "\n拓展 A 自检：" << (summaryOk ? "全部符合预期。" : "存在不符合预期的结果！") << "\n";
    return summaryOk ? 0 : 1;
}
