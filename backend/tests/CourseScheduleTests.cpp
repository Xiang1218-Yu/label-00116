#include <iostream>
#include <cassert>
#include <vector>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "../src/CourseScheduleGreedy.h"

using namespace std;

void testCourseScheduleEdgeCases();
void testCourseScheduleFunctionalTests();
void runCourseScheduleAllTests();

int main() {
    cout << "========================================" << endl;
    cout << "      课程表优化模块独立测试" << endl;
    cout << "========================================" << endl;
    
    runCourseScheduleAllTests();
    
    cout << "\n========================================" << endl;
    cout << "        所有测试执行完成" << endl;
    cout << "========================================" << endl;
    
    return 0;
}

void runCourseScheduleAllTests() {
    cout << "\n开始执行课程表优化所有测试..." << endl;
    
    try {
        testCourseScheduleEdgeCases();
        testCourseScheduleFunctionalTests();
        
        cout << "\n✓ 课程表优化所有测试用例通过！" << endl;
    } catch (const exception& e) {
        cout << "\n✗ 测试失败: " << e.what() << endl;
        throw;
    }
}

void testCourseScheduleEdgeCases() {
    cout << "\n=== 课程表优化边界测试 ===" << endl;
    
    CourseScheduleGreedy scheduler;
    int passedTests = 0;
    
    cout << "测试1: 空课程列表（异常测试）..." << endl;
    vector<Course> emptyCourses;
    bool exceptionCaught = false;
    try {
        scheduler.optimizeSchedule(emptyCourses);
    } catch (const InvalidInputException& e) {
        exceptionCaught = true;
        cout << "  捕获预期异常: " << e.what() << endl;
    }
    assert(exceptionCaught && "空课程列表应该抛出InvalidInputException");
    passedTests++;
    cout << "✓ 空课程列表测试通过（正确抛出异常）" << endl;
    
    cout << "测试2: 单门课程..." << endl;
    scheduler.clearSelection();
    vector<Course> singleCourse = {
        Course(1, "测试课程", 480, 570, 1, 3, 8)
    };
    vector<Course> result2 = scheduler.optimizeSchedule(singleCourse);
    assert(result2.size() == 1);
    assert(result2[0].courseId == 1);
    assert(scheduler.getTotalCredits() == 3);
    assert(scheduler.getTotalPriorityScore() == 8);
    passedTests++;
    cout << "✓ 单门课程测试通过" << endl;
    
    cout << "测试3: 全部冲突的课程..." << endl;
    scheduler.clearSelection();
    vector<Course> conflictCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 10),
        Course(2, "课程2", 500, 590, 1, 3, 9),
        Course(3, "课程3", 520, 610, 1, 3, 8)
    };
    vector<Course> result3 = scheduler.optimizeSchedule(conflictCourses);
    assert(result3.size() == 1);
    assert(result3[0].courseId == 1);
    assert(scheduler.getTotalCredits() == 3);
    assert(scheduler.getTotalPriorityScore() == 10);
    passedTests++;
    cout << "✓ 全部冲突课程测试通过" << endl;
    
    cout << "测试4: 时间边界测试..." << endl;
    scheduler.clearSelection();
    vector<Course> boundaryCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 8),
        Course(2, "课程2", 570, 660, 1, 3, 9)
    };
    vector<Course> result4 = scheduler.optimizeSchedule(boundaryCourses);
    assert(result4.size() == 2 && "两门课时间相邻应该都能选");
    assert(scheduler.getTotalCredits() == 6);
    passedTests++;
    cout << "✓ 时间边界测试通过" << endl;
    
    cout << "测试5: 不同星期的课程..." << endl;
    scheduler.clearSelection();
    vector<Course> diffDayCourses = {
        Course(1, "周一课程", 480, 600, 1, 3, 8),
        Course(2, "周二课程", 480, 600, 2, 3, 9),
        Course(3, "周三课程", 480, 600, 3, 3, 7)
    };
    vector<Course> result5 = scheduler.optimizeSchedule(diffDayCourses);
    assert(result5.size() == 3 && "不同星期应该都能选");
    assert(scheduler.getTotalCredits() == 9);
    assert(scheduler.getTotalPriorityScore() == 24);
    passedTests++;
    cout << "✓ 不同星期课程测试通过" << endl;
    
    cout << "测试6: 时间冲突检测函数..." << endl;
    Course c1(1, "课程A", 480, 600, 1, 3, 8);
    Course c2(2, "课程B", 540, 660, 1, 3, 9);
    Course c3(3, "课程C", 540, 660, 2, 3, 9);
    Course c4(4, "课程D", 600, 660, 1, 3, 9);
    assert(scheduler.hasTimeConflict(c1, c2) == true);
    assert(scheduler.hasTimeConflict(c1, c3) == false);
    assert(scheduler.hasTimeConflict(c1, c4) == false);
    passedTests++;
    cout << "✓ 时间冲突检测函数测试通过" << endl;
    
    cout << "测试7: 课程优先级排序..." << endl;
    vector<Course> coursesToSort = {
        Course(1, "课程1", 0, 0, 1, 2, 5),
        Course(2, "课程2", 0, 0, 1, 3, 8),
        Course(3, "课程3", 0, 0, 1, 4, 5)
    };
    sort(coursesToSort.begin(), coursesToSort.end(), CourseScheduleGreedy::compareCourses);
    assert(coursesToSort[0].courseId == 2);
    assert(coursesToSort[1].courseId == 3);
    assert(coursesToSort[2].courseId == 1);
    passedTests++;
    cout << "✓ 课程优先级排序测试通过" << endl;
    
    cout << "测试8: 无效参数异常检测..." << endl;
    bool invalidIdCaught = false;
    try {
        vector<Course> invalidCourse = {
            Course(-1, "无效ID", 480, 570, 1, 3, 8)
        };
        scheduler.optimizeSchedule(invalidCourse);
    } catch (const InvalidInputException& e) {
        invalidIdCaught = true;
        cout << "  捕获课程ID异常: " << e.what() << endl;
    }
    assert(invalidIdCaught);
    passedTests++;
    cout << "✓ 无效参数测试通过" << endl;
    
    cout << "✓ 课程表优化边界测试完成！共通过 " << passedTests << " 个子测试" << endl;
}

void testCourseScheduleFunctionalTests() {
    cout << "\n========================================" << endl;
    cout << "     课程表优化功能自动化测试" << endl;
    cout << "========================================" << endl;
    
    CourseScheduleGreedy scheduler;
    int passedTests = 0;
    
    cout << "\n功能测试1: 典型一周课程表场景（20门可选课程）..." << endl;
    scheduler.clearSelection();
    vector<Course> weeklyCourses = {
        Course(1, "高等数学", 480, 570, 1, 4, 9),
        Course(2, "线性代数", 480, 570, 1, 3, 8),
        Course(3, "大学物理", 570, 660, 1, 4, 10),
        Course(4, "程序设计", 660, 750, 1, 3, 7),
        Course(5, "数据结构", 480, 570, 2, 3, 9),
        Course(6, "操作系统", 570, 660, 2, 4, 10),
        Course(7, "计算机网络", 570, 660, 2, 3, 8),
        Course(8, "软件工程", 660, 750, 2, 3, 7),
        Course(9, "概率论", 480, 570, 3, 3, 8),
        Course(10, "数理统计", 480, 600, 3, 3, 9),
        Course(11, "离散数学", 600, 690, 3, 3, 7),
        Course(12, "数值分析", 690, 780, 3, 3, 6),
        Course(13, "数据库原理", 480, 570, 4, 3, 8),
        Course(14, "编译原理", 570, 660, 4, 3, 9),
        Course(15, "人工智能", 660, 750, 4, 3, 10),
        Course(16, "机器学习", 480, 600, 5, 4, 10),
        Course(17, "深度学习", 480, 600, 5, 3, 9),
        Course(18, "计算机视觉", 600, 720, 5, 3, 8),
        Course(19, "自然语言处理", 600, 720, 5, 3, 7),
        Course(20, "素质教育", 540, 630, 6, 2, 5)
    };
    
    vector<Course> weeklyResult = scheduler.optimizeSchedule(weeklyCourses);
    cout << "  最优课程表包含 " << weeklyResult.size() << " 门课程" << endl;
    cout << "  总学分: " << scheduler.getTotalCredits() << endl;
    cout << "  总优先级得分: " << scheduler.getTotalPriorityScore() << endl;
    
    bool hasConflict = false;
    for (size_t i = 0; i < weeklyResult.size(); i++) {
        for (size_t j = i + 1; j < weeklyResult.size(); j++) {
            if (scheduler.hasTimeConflict(weeklyResult[i], weeklyResult[j])) {
                hasConflict = true;
            }
        }
    }
    assert(!hasConflict && "课程表优化结果应该没有时间冲突");
    
    int foundHighPriority = 0;
    for (const auto& c : weeklyResult) {
        if (c.priority >= 9) foundHighPriority++;
    }
    cout << "  选中的高优先级（≥9）课程数: " << foundHighPriority << endl;
    assert(foundHighPriority >= 8 && "应该选中大部分高优先级课程");
    passedTests++;
    cout << "✓ 典型一周课程表功能测试通过" << endl;
    
    cout << "\n功能测试2: 大规模课程数据（60门课程性能测试）..." << endl;
    scheduler.clearSelection();
    vector<Course> largeScaleCourses;
    srand(42);
    
    for (int i = 1; i <= 60; i++) {
        int day = (rand() % 7) + 1;
        int startHour = (rand() % 12) + 8;
        int duration = 60 + (rand() % 3) * 30;
        int startMin = startHour * 60;
        int endMin = startMin + duration;
        int credits = (rand() % 4) + 2;
        int priority = (rand() % 10) + 1;
        
        largeScaleCourses.emplace_back(
            i, "课程" + to_string(i), startMin, endMin, day, credits, priority
        );
    }
    
    clock_t startTime = clock();
    vector<Course> largeResult = scheduler.optimizeSchedule(largeScaleCourses);
    clock_t endTime = clock();
    double elapsedTime = double(endTime - startTime) / CLOCKS_PER_SEC * 1000;
    
    cout << "  输入课程数: 60" << endl;
    cout << "  选中课程数: " << largeResult.size() << endl;
    cout << "  计算耗时: " << elapsedTime << " ms" << endl;
    cout << "  总学分: " << scheduler.getTotalCredits() << endl;
    
    bool largeConflict = false;
    for (size_t i = 0; i < largeResult.size(); i++) {
        for (size_t j = i + 1; j < largeResult.size(); j++) {
            if (scheduler.hasTimeConflict(largeResult[i], largeResult[j])) {
                largeConflict = true;
            }
        }
    }
    assert(!largeConflict && "大规模数据结果也应该无冲突");
    assert(elapsedTime < 1000 && "贪心算法应该在1秒内完成计算");
    passedTests++;
    cout << "✓ 大规模课程数据测试通过" << endl;
    
    cout << "\n功能测试3: 学分最大化组合验证..." << endl;
    scheduler.clearSelection();
    vector<Course> creditTestCourses = {
        Course(1, "高学分低优先级", 480, 600, 1, 6, 7),
        Course(2, "高分低学分A", 480, 520, 1, 1, 10),
        Course(3, "高分低学分B", 520, 560, 1, 1, 9),
        Course(4, "高分低学分C", 560, 600, 1, 1, 8),
    };
    vector<Course> creditResult = scheduler.optimizeSchedule(creditTestCourses);
    
    cout << "  选中课程数: " << creditResult.size() << endl;
    cout << "  总学分: " << scheduler.getTotalCredits() << endl;
    cout << "  总优先级: " << scheduler.getTotalPriorityScore() << endl;
    
    assert(creditResult.size() == 3);
    assert(scheduler.getTotalPriorityScore() == 27);
    passedTests++;
    cout << "✓ 学分与优先级权衡测试通过（优先级优先符合贪心定义）" << endl;
    
    cout << "\n功能测试4: 复杂冲突链验证..." << endl;
    scheduler.clearSelection();
    vector<Course> chainCourses = {
        Course(1, "课程A", 480, 540, 1, 3, 6),
        Course(2, "课程B", 510, 570, 1, 3, 10),
        Course(3, "课程C", 540, 600, 1, 3, 8),
        Course(4, "课程D", 600, 660, 1, 3, 9),
    };
    vector<Course> chainResult = scheduler.optimizeSchedule(chainCourses);
    
    cout << "  选中课程: ";
    for (const auto& c : chainResult) cout << c.courseName << " ";
    cout << "\n  总优先级得分: " << scheduler.getTotalPriorityScore() << endl;
    
    bool courseBSelected = false;
    for (const auto& c : chainResult) {
        if (c.courseId == 2) courseBSelected = true;
    }
    assert(courseBSelected && "最高优先级的课程B应被选中");
    assert(scheduler.getTotalPriorityScore() >= 15);
    passedTests++;
    cout << "✓ 复杂冲突链验证通过" << endl;
    
    cout << "\n========================================" << endl;
    cout << "✓ 课程表优化功能自动化测试全部完成！共通过 " << passedTests << " 项功能测试" << endl;
    cout << "========================================" << endl;
}