#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include "../src/CourseScheduleGreedy.h"

using namespace std;

/**
 * 课程表优化功能自动化测试
 * 根据README题目要求，全面测试课程表优化功能的正确性
 */

// 测试统计结构体
struct TestStats {
    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;
    vector<string> failedTestNames;
    
    void recordPass() {
        totalTests++;
        passedTests++;
    }
    
    void recordFail(const string& testName) {
        totalTests++;
        failedTests++;
        failedTestNames.push_back(testName);
    }
    
    void printSummary() const {
        cout << "\n========================================" << endl;
        cout << "        课程表优化自动化测试报告" << endl;
        cout << "========================================" << endl;
        cout << "总测试数: " << totalTests << endl;
        cout << "通过: " << passedTests << " ✓" << endl;
        cout << "失败: " << failedTests << " ✗" << endl;
        
        if (!failedTestNames.empty()) {
            cout << "\n失败的测试用例:" << endl;
            for (const auto& name : failedTestNames) {
                cout << "  - " << name << endl;
            }
        }
        
        double passRate = totalTests > 0 ? (double)passedTests / totalTests * 100 : 0;
        cout << "\n通过率: " << fixed << setprecision(2) << passRate << "%" << endl;
        cout << "========================================" << endl;
    }
};

// 全局测试统计
TestStats stats;

// 辅助函数：检查两个课程是否相等
bool coursesEqual(const Course& a, const Course& b) {
    return a.courseId == b.courseId &&
           a.courseName == b.courseName &&
           a.startTime == b.startTime &&
           a.endTime == b.endTime &&
           a.dayOfWeek == b.dayOfWeek &&
           a.credits == b.credits &&
           a.priority == b.priority;
}

// 辅助函数：检查结果中是否包含指定课程ID
bool containsCourseId(const vector<Course>& result, int courseId) {
    for (const auto& c : result) {
        if (c.courseId == courseId) return true;
    }
    return false;
}

// 辅助函数：验证课程表无冲突
bool validateNoConflicts(const vector<Course>& courses) {
    for (size_t i = 0; i < courses.size(); i++) {
        for (size_t j = i + 1; j < courses.size(); j++) {
            // 检查时间冲突
            if (courses[i].dayOfWeek == courses[j].dayOfWeek) {
                // 时间段重叠检测
                bool conflict = !(courses[i].endTime <= courses[j].startTime || 
                                  courses[j].endTime <= courses[i].startTime);
                if (conflict) return false;
            }
        }
    }
    return true;
}

// 辅助函数：计算总学分
int calculateTotalCredits(const vector<Course>& courses) {
    int total = 0;
    for (const auto& c : courses) {
        total += c.credits;
    }
    return total;
}

// 辅助函数：计算总优先级
int calculateTotalPriority(const vector<Course>& courses) {
    int total = 0;
    for (const auto& c : courses) {
        total += c.priority;
    }
    return total;
}

// ========== 测试用例1：基本功能测试 ==========
void testBasicFunctionality() {
    cout << "\n--- 测试用例1: 基本功能测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 创建测试课程数据（无冲突）
    vector<Course> courses = {
        Course(1, "高等数学", 480, 570, 1, 4, 9),   // 周一 8:00-9:30
        Course(2, "线性代数", 600, 690, 1, 3, 7),   // 周一 10:00-11:30
        Course(3, "数据结构", 480, 570, 2, 3, 10),  // 周二 8:00-9:30
        Course(4, "计算机网络", 600, 690, 2, 3, 8)  // 周二 10:00-11:30
    };
    
    vector<Course> result = scheduler.optimizeSchedule(courses);
    
    // 验证：所有课程都应该被选中（无冲突）
    if (result.size() == 4 && validateNoConflicts(result)) {
        cout << "✓ 基本功能测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "✗ 基本功能测试失败" << endl;
        stats.recordFail("testBasicFunctionality");
    }
}

// ========== 测试用例2：冲突检测逻辑测试 ==========
void testConflictDetection() {
    cout << "\n--- 测试用例2: 冲突检测逻辑测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 测试2.1：完全重叠冲突
    cout << "  测试2.1: 完全重叠冲突..." << endl;
    Course c1(1, "课程A", 480, 600, 1, 3, 10);  // 8:00-10:00
    Course c2(2, "课程B", 480, 600, 1, 3, 8);   // 8:00-10:00（完全重叠）
    
    if (scheduler.hasTimeConflict(c1, c2)) {
        cout << "  ✓ 完全重叠冲突检测通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 完全重叠冲突检测失败" << endl;
        stats.recordFail("testConflictDetection_FullOverlap");
    }
    
    // 测试2.2：部分重叠冲突
    cout << "  测试2.2: 部分重叠冲突..." << endl;
    Course c3(3, "课程C", 480, 570, 1, 3, 9);   // 8:00-9:30
    Course c4(4, "课程D", 540, 630, 1, 3, 7);   // 9:00-10:30（部分重叠）
    
    if (scheduler.hasTimeConflict(c3, c4)) {
        cout << "  ✓ 部分重叠冲突检测通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 部分重叠冲突检测失败" << endl;
        stats.recordFail("testConflictDetection_PartialOverlap");
    }
    
    // 测试2.3：包含关系冲突
    cout << "  测试2.3: 包含关系冲突..." << endl;
    Course c5(5, "课程E", 480, 660, 1, 3, 8);   // 8:00-11:00
    Course c6(6, "课程F", 540, 600, 1, 3, 9);   // 9:00-10:00（被包含）
    
    if (scheduler.hasTimeConflict(c5, c6)) {
        cout << "  ✓ 包含关系冲突检测通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 包含关系冲突检测失败" << endl;
        stats.recordFail("testConflictDetection_Containment");
    }
    
    // 测试2.4：无冲突（不同星期）
    cout << "  测试2.4: 不同星期无冲突..." << endl;
    Course c7(7, "课程G", 480, 570, 1, 3, 8);   // 周一 8:00-9:30
    Course c8(8, "课程H", 480, 570, 2, 3, 9);   // 周二 8:00-9:30（不同星期）
    
    if (!scheduler.hasTimeConflict(c7, c8)) {
        cout << "  ✓ 不同星期无冲突检测通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 不同星期无冲突检测失败" << endl;
        stats.recordFail("testConflictDetection_DifferentDay");
    }
    
    // 测试2.5：无冲突（相邻时间）
    cout << "  测试2.5: 相邻时间无冲突..." << endl;
    Course c9(9, "课程I", 480, 570, 1, 3, 8);   // 8:00-9:30
    Course c10(10, "课程J", 570, 660, 1, 3, 9); // 9:30-11:00（刚好不冲突）
    
    if (!scheduler.hasTimeConflict(c9, c10)) {
        cout << "  ✓ 相邻时间无冲突检测通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 相邻时间无冲突检测失败" << endl;
        stats.recordFail("testConflictDetection_AdjacentTime");
    }
}

// ========== 测试用例3：贪心算法优先级测试 ==========
void testGreedyPriority() {
    cout << "\n--- 测试用例3: 贪心算法优先级测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 创建有冲突的课程，测试优先级选择
    vector<Course> courses = {
        Course(1, "低优先级课程", 480, 570, 1, 3, 5),  // 优先级5
        Course(2, "高优先级课程", 480, 570, 1, 3, 10), // 优先级10（与课程1冲突）
        Course(3, "中优先级课程", 600, 690, 1, 3, 7)   // 优先级7（不冲突）
    };
    
    vector<Course> result = scheduler.optimizeSchedule(courses);
    
    // 验证：应该选择高优先级课程（课程2）而不是低优先级课程（课程1）
    bool hasHighPriority = containsCourseId(result, 2);
    bool hasLowPriority = containsCourseId(result, 1);
    bool hasMediumPriority = containsCourseId(result, 3);
    bool noConflicts = validateNoConflicts(result);
    
    if (hasHighPriority && !hasLowPriority && hasMediumPriority && noConflicts) {
        cout << "✓ 贪心优先级测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "✗ 贪心优先级测试失败" << endl;
        cout << "  高优先级课程选中: " << (hasHighPriority ? "是" : "否") << endl;
        cout << "  低优先级课程选中: " << (hasLowPriority ? "是" : "否") << endl;
        cout << "  中优先级课程选中: " << (hasMediumPriority ? "是" : "否") << endl;
        stats.recordFail("testGreedyPriority");
    }
}

// ========== 测试用例4：学分最大化测试 ==========
void testCreditMaximization() {
    cout << "\n--- 测试用例4: 学分最大化测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 测试：相同优先级时，学分高的优先
    vector<Course> courses = {
        Course(1, "低学分课程", 480, 570, 1, 2, 8),  // 2学分
        Course(2, "高学分课程", 480, 570, 1, 4, 8),  // 4学分（与课程1冲突）
        Course(3, "其他课程", 600, 690, 1, 3, 8)     // 不冲突
    };
    
    vector<Course> result = scheduler.optimizeSchedule(courses);
    
    // 验证：应该选择学分更高的课程
    bool hasHighCredit = containsCourseId(result, 2);
    bool hasLowCredit = containsCourseId(result, 1);
    int totalCredits = calculateTotalCredits(result);
    
    if (hasHighCredit && !hasLowCredit && totalCredits == 7) {
        cout << "✓ 学分最大化测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "✗ 学分最大化测试失败" << endl;
        cout << "  总学分: " << totalCredits << " (期望: 7)" << endl;
        stats.recordFail("testCreditMaximization");
    }
}

// ========== 测试用例5：复杂场景测试 ==========
void testComplexScenario() {
    cout << "\n--- 测试用例5: 复杂场景测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 创建复杂场景：多星期、多时间段、多冲突
    vector<Course> courses = {
        // 周一课程
        Course(1, "数学", 480, 570, 1, 4, 10),      // 8:00-9:30
        Course(2, "物理", 540, 630, 1, 3, 8),       // 9:00-10:30（与数学冲突）
        Course(3, "化学", 660, 750, 1, 3, 7),       // 11:00-12:30（不冲突）
        
        // 周二课程
        Course(4, "英语", 480, 570, 2, 3, 9),       // 8:00-9:30
        Course(5, "编程", 480, 570, 2, 4, 10),      // 8:00-9:30（与英语冲突）
        Course(6, "体育", 600, 690, 2, 2, 6),       // 10:00-11:30（不冲突）
        
        // 周三课程
        Course(7, "历史", 480, 570, 3, 2, 5),       // 8:00-9:30
        Course(8, "地理", 600, 690, 3, 2, 4),       // 10:00-11:30
        
        // 跨天课程（无冲突）
        Course(9, "选修A", 720, 810, 1, 2, 3),      // 周一 12:00-13:30
        Course(10, "选修B", 720, 810, 2, 2, 3)      // 周二 12:00-13:30
    };
    
    vector<Course> result = scheduler.optimizeSchedule(courses);
    
    // 验证：结果无冲突
    bool noConflicts = validateNoConflicts(result);
    
    // 验证：高优先级课程被选中
    bool hasMath = containsCourseId(result, 1);      // 优先级10
    bool hasProgramming = containsCourseId(result, 5); // 优先级10
    bool hasPhysics = containsCourseId(result, 2);   // 优先级8，与数学冲突
    bool hasEnglish = containsCourseId(result, 4);   // 优先级9，与编程冲突
    
    if (noConflicts && hasMath && hasProgramming && !hasPhysics && !hasEnglish) {
        cout << "✓ 复杂场景测试通过" << endl;
        cout << "  选中课程数: " << result.size() << endl;
        cout << "  总学分: " << calculateTotalCredits(result) << endl;
        cout << "  总优先级: " << calculateTotalPriority(result) << endl;
        stats.recordPass();
    } else {
        cout << "✗ 复杂场景测试失败" << endl;
        cout << "  无冲突: " << (noConflicts ? "是" : "否") << endl;
        stats.recordFail("testComplexScenario");
    }
}

// ========== 测试用例6：边界条件测试 ==========
void testEdgeCases() {
    cout << "\n--- 测试用例6: 边界条件测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 测试6.1：单门课程
    cout << "  测试6.1: 单门课程..." << endl;
    vector<Course> singleCourse = {
        Course(1, "唯一课程", 480, 570, 1, 3, 8)
    };
    vector<Course> result1 = scheduler.optimizeSchedule(singleCourse);
    if (result1.size() == 1 && result1[0].courseId == 1) {
        cout << "  ✓ 单门课程测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 单门课程测试失败" << endl;
        stats.recordFail("testEdgeCases_SingleCourse");
    }
    
    // 测试6.2：全部冲突的课程
    cout << "  测试6.2: 全部冲突的课程..." << endl;
    vector<Course> allConflict = {
        Course(1, "课程A", 480, 570, 1, 3, 10),
        Course(2, "课程B", 510, 600, 1, 3, 9),
        Course(3, "课程C", 540, 630, 1, 3, 8)
    };
    vector<Course> result2 = scheduler.optimizeSchedule(allConflict);
    if (result2.size() == 1 && result2[0].courseId == 1) {
        cout << "  ✓ 全部冲突测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 全部冲突测试失败" << endl;
        stats.recordFail("testEdgeCases_AllConflict");
    }
    
    // 测试6.3：时间边界（0点和1440点）
    cout << "  测试6.3: 时间边界..." << endl;
    vector<Course> boundaryTime = {
        Course(1, "早课", 0, 90, 1, 3, 8),          // 0:00-1:30
        Course(2, "晚课", 1350, 1440, 1, 3, 9)      // 22:30-24:00
    };
    vector<Course> result3 = scheduler.optimizeSchedule(boundaryTime);
    if (result3.size() == 2 && validateNoConflicts(result3)) {
        cout << "  ✓ 时间边界测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 时间边界测试失败" << endl;
        stats.recordFail("testEdgeCases_BoundaryTime");
    }
    
    // 测试6.4：星期边界（1和7）
    cout << "  测试6.4: 星期边界..." << endl;
    vector<Course> boundaryDay = {
        Course(1, "周一课", 480, 570, 1, 3, 8),
        Course(2, "周日课", 480, 570, 7, 3, 9)
    };
    vector<Course> result4 = scheduler.optimizeSchedule(boundaryDay);
    if (result4.size() == 2 && validateNoConflicts(result4)) {
        cout << "  ✓ 星期边界测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "  ✗ 星期边界测试失败" << endl;
        stats.recordFail("testEdgeCases_BoundaryDay");
    }
}

// ========== 测试用例7：输入验证测试 ==========
void testInputValidation() {
    cout << "\n--- 测试用例7: 输入验证测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 测试7.1：无效课程编号
    cout << "  测试7.1: 无效课程编号..." << endl;
    vector<Course> invalidId = {
        Course(-1, "无效课程", 480, 570, 1, 3, 8)
    };
    try {
        scheduler.optimizeSchedule(invalidId);
        cout << "  ✗ 无效课程编号测试失败（应抛出异常）" << endl;
        stats.recordFail("testInputValidation_InvalidId");
    } catch (const InvalidInputException& e) {
        cout << "  ✓ 无效课程编号测试通过" << endl;
        stats.recordPass();
    }
    
    // 测试7.2：无效时间（开始时间>=结束时间）
    cout << "  测试7.2: 无效时间..." << endl;
    vector<Course> invalidTime = {
        Course(1, "无效时间课程", 570, 480, 1, 3, 8)
    };
    try {
        scheduler.optimizeSchedule(invalidTime);
        cout << "  ✗ 无效时间测试失败（应抛出异常）" << endl;
        stats.recordFail("testInputValidation_InvalidTime");
    } catch (const InvalidInputException& e) {
        cout << "  ✓ 无效时间测试通过" << endl;
        stats.recordPass();
    }
    
    // 测试7.3：无效星期
    cout << "  测试7.3: 无效星期..." << endl;
    vector<Course> invalidDay = {
        Course(1, "无效星期课程", 480, 570, 8, 3, 8)
    };
    try {
        scheduler.optimizeSchedule(invalidDay);
        cout << "  ✗ 无效星期测试失败（应抛出异常）" << endl;
        stats.recordFail("testInputValidation_InvalidDay");
    } catch (const InvalidInputException& e) {
        cout << "  ✓ 无效星期测试通过" << endl;
        stats.recordPass();
    }
    
    // 测试7.4：无效学分
    cout << "  测试7.4: 无效学分..." << endl;
    vector<Course> invalidCredits = {
        Course(1, "无效学分课程", 480, 570, 1, 15, 8)
    };
    try {
        scheduler.optimizeSchedule(invalidCredits);
        cout << "  ✗ 无效学分测试失败（应抛出异常）" << endl;
        stats.recordFail("testInputValidation_InvalidCredits");
    } catch (const InvalidInputException& e) {
        cout << "  ✓ 无效学分测试通过" << endl;
        stats.recordPass();
    }
    
    // 测试7.5：无效优先级
    cout << "  测试7.5: 无效优先级..." << endl;
    vector<Course> invalidPriority = {
        Course(1, "无效优先级课程", 480, 570, 1, 3, 15)
    };
    try {
        scheduler.optimizeSchedule(invalidPriority);
        cout << "  ✗ 无效优先级测试失败（应抛出异常）" << endl;
        stats.recordFail("testInputValidation_InvalidPriority");
    } catch (const InvalidInputException& e) {
        cout << "  ✓ 无效优先级测试通过" << endl;
        stats.recordPass();
    }
}

// ========== 测试用例8：性能测试 ==========
void testPerformance() {
    cout << "\n--- 测试用例8: 性能测试 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 生成大量课程数据
    vector<Course> largeCourses;
    for (int i = 1; i <= 50; i++) {
        int day = (i % 7) + 1;
        int start = 480 + (i % 8) * 60;  // 8:00开始，每小时一门
        int end = start + 90;  // 1.5小时课程
        int credits = (i % 5) + 1;
        int priority = (i % 10) + 1;
        
        string name = "课程" + to_string(i);
        largeCourses.push_back(Course(i, name, start, end, day, credits, priority));
    }
    
    auto startTime = chrono::high_resolution_clock::now();
    vector<Course> result = scheduler.optimizeSchedule(largeCourses);
    auto endTime = chrono::high_resolution_clock::now();
    
    auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);
    
    cout << "  课程数量: 50" << endl;
    cout << "  选中课程: " << result.size() << endl;
    cout << "  执行时间: " << duration.count() << " ms" << endl;
    
    if (duration.count() < 1000 && validateNoConflicts(result)) {
        cout << "✓ 性能测试通过" << endl;
        stats.recordPass();
    } else {
        cout << "✗ 性能测试失败" << endl;
        stats.recordFail("testPerformance");
    }
}

// ========== 测试用例9：README题目要求验证 ==========
void testReadmeRequirements() {
    cout << "\n--- 测试用例9: README题目要求验证 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 根据README要求创建测试数据
    // 输入：学生课程偏好列表（含课程编号、时间、学分、兴趣优先级）
    vector<Course> courses = {
        Course(101, "高等数学", 480, 570, 1, 4, 9),    // 周一 8:00-9:30, 4学分, 优先级9
        Course(102, "大学英语", 540, 630, 1, 3, 7),    // 周一 9:00-10:30, 3学分, 优先级7（与数学冲突）
        Course(103, "数据结构", 480, 570, 2, 3, 10),   // 周二 8:00-9:30, 3学分, 优先级10
        Course(104, "计算机网络", 600, 690, 2, 3, 8),  // 周二 10:00-11:30, 3学分, 优先级8
        Course(105, "操作系统", 480, 570, 3, 3, 9),    // 周三 8:00-9:30, 3学分, 优先级9
        Course(106, "数据库原理", 540, 630, 3, 3, 6)   // 周三 9:00-10:30, 3学分, 优先级6（与OS冲突）
    };
    
    vector<Course> result = scheduler.optimizeSchedule(courses);
    
    // 验证输出要求：
    // 1. 无时间冲突
    bool noConflicts = validateNoConflicts(result);
    
    // 2. 优先级最高的课程组合
    int totalPriority = calculateTotalPriority(result);
    int expectedPriority = 9 + 10 + 8 + 9;  // 数学+数据结构+计网+OS
    
    // 3. 验证冲突检测逻辑工作正常
    bool conflictDetectionWorks = !containsCourseId(result, 102) && !containsCourseId(result, 106);
    
    cout << "  输入课程数: " << courses.size() << endl;
    cout << "  输出课程数: " << result.size() << endl;
    cout << "  总学分: " << calculateTotalCredits(result) << endl;
    cout << "  总优先级: " << totalPriority << endl;
    cout << "  无冲突: " << (noConflicts ? "是" : "否") << endl;
    
    if (noConflicts && totalPriority == expectedPriority && conflictDetectionWorks) {
        cout << "✓ README题目要求验证通过" << endl;
        cout << "  ✓ 输入：学生课程偏好列表（含课程编号、时间、学分、兴趣优先级）" << endl;
        cout << "  ✓ 输出：无时间冲突且优先级最高的课程组合" << endl;
        cout << "  ✓ 冲突检测逻辑工作正常" << endl;
        stats.recordPass();
    } else {
        cout << "✗ README题目要求验证失败" << endl;
        stats.recordFail("testReadmeRequirements");
    }
}

// ========== 测试用例10：更复杂的场景测试（多维度冲突） ==========
void testComplexScenariosAdvanced() {
    cout << "\n--- 测试用例10: 复杂场景测试（多维度冲突） ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 场景1：链式冲突 - A冲突B，B冲突C，但A不直接冲突C
    cout << "  场景1: 链式冲突..." << endl;
    {
        vector<Course> chainConflict = {
            Course(1, "课程A", 480, 570, 1, 3, 10),   // 8:00-9:30
            Course(2, "课程B", 540, 630, 1, 3, 9),    // 9:00-10:30（与A冲突）
            Course(3, "课程C", 600, 690, 1, 3, 8)     // 10:00-11:30（与B冲突，但不与A冲突）
        };
        vector<Course> result = scheduler.optimizeSchedule(chainConflict);
        // 贪心策略：选A(10)，跳过B(冲突)，选C(8)
        bool hasA = containsCourseId(result, 1);
        bool hasB = containsCourseId(result, 2);
        bool hasC = containsCourseId(result, 3);
        bool noConflicts = validateNoConflicts(result);
        
        if (hasA && !hasB && hasC && noConflicts && result.size() == 2) {
            cout << "  ✓ 链式冲突测试通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 链式冲突测试失败" << endl;
            stats.recordFail("testComplexScenariosAdvanced_ChainConflict");
        }
    }
    
    // 场景2：多星期密集课程表
    cout << "  场景2: 多星期密集课程表..." << endl;
    {
        vector<Course> denseSchedule = {
            // 周一全天课程
            Course(1, "周一早1", 480, 570, 1, 2, 8),
            Course(2, "周一早2", 540, 630, 1, 2, 7),
            Course(3, "周一午1", 720, 810, 1, 2, 6),
            Course(4, "周一午2", 780, 870, 1, 2, 5),
            // 周二全天课程
            Course(5, "周二早1", 480, 570, 2, 2, 10),
            Course(6, "周二早2", 540, 630, 2, 2, 9),
            Course(7, "周二午1", 720, 810, 2, 2, 8),
            Course(8, "周二午2", 780, 870, 2, 2, 7),
            // 周三全天课程
            Course(9, "周三早1", 480, 570, 3, 2, 6),
            Course(10, "周三早2", 540, 630, 3, 2, 5),
            Course(11, "周三午1", 720, 810, 3, 2, 4),
            Course(12, "周三午2", 780, 870, 3, 2, 3)
        };
        vector<Course> result = scheduler.optimizeSchedule(denseSchedule);
        bool noConflicts = validateNoConflicts(result);
        // 每天应该能选2门（早1和午1或早2和午2，取决于优先级）
        if (noConflicts && result.size() >= 3) {
            cout << "  ✓ 多星期密集课程表测试通过 (选中" << result.size() << "门)" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 多星期密集课程表测试失败" << endl;
            stats.recordFail("testComplexScenariosAdvanced_DenseSchedule");
        }
    }
    
    // 场景3：跨星期相同时间课程
    cout << "  场景3: 跨星期相同时间课程..." << endl;
    {
        vector<Course> sameTimeDifferentDays = {
            Course(1, "周一数学", 480, 570, 1, 3, 8),
            Course(2, "周二数学", 480, 570, 2, 3, 8),
            Course(3, "周三数学", 480, 570, 3, 3, 8),
            Course(4, "周四数学", 480, 570, 4, 3, 8),
            Course(5, "周五数学", 480, 570, 5, 3, 8)
        };
        vector<Course> result = scheduler.optimizeSchedule(sameTimeDifferentDays);
        bool noConflicts = validateNoConflicts(result);
        // 不同星期的课程不应该冲突，应该全部选中
        if (noConflicts && result.size() == 5) {
            cout << "  ✓ 跨星期相同时间课程测试通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 跨星期相同时间课程测试失败" << endl;
            stats.recordFail("testComplexScenariosAdvanced_SameTimeDifferentDays");
        }
    }
    
    // 场景4：高学分低优先级 vs 低学分高优先级
    cout << "  场景4: 高学分低优先级 vs 低学分高优先级..." << endl;
    {
        vector<Course> creditVsPriority = {
            Course(1, "高学分低优先级", 480, 570, 1, 5, 5),  // 5学分，优先级5
            Course(2, "低学分高优先级", 480, 570, 1, 2, 10)  // 2学分，优先级10（冲突）
        };
        vector<Course> result = scheduler.optimizeSchedule(creditVsPriority);
        // 贪心策略：优先级优先，应该选课程2
        bool hasHighPriority = containsCourseId(result, 2);
        bool noConflicts = validateNoConflicts(result);
        
        if (hasHighPriority && noConflicts && result.size() == 1) {
            cout << "  ✓ 学分vs优先级测试通过（优先级优先）" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 学分vs优先级测试失败" << endl;
            stats.recordFail("testComplexScenariosAdvanced_CreditVsPriority");
        }
    }
}

// ========== 测试用例11：优先级策略详细验证 ==========
void testPriorityStrategyDetailed() {
    cout << "\n--- 测试用例11: 优先级策略详细验证 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 测试排序策略：优先级 > 学分 > 课程编号
    cout << "  测试排序策略: 优先级 > 学分 > 课程编号..." << endl;
    {
        vector<Course> sortTest = {
            Course(3, "课程C", 480, 570, 1, 5, 8),  // ID=3, 学分5, 优先级8
            Course(1, "课程A", 480, 570, 1, 3, 8),  // ID=1, 学分3, 优先级8（与C冲突）
            Course(2, "课程B", 480, 570, 1, 4, 8),  // ID=2, 学分4, 优先级8（与A,C冲突）
            Course(4, "课程D", 600, 690, 1, 3, 7)   // ID=4, 学分3, 优先级7（不冲突）
        };
        vector<Course> result = scheduler.optimizeSchedule(sortTest);
        
        // 排序规则：优先级相同(8)，按学分排序：C(5) > B(4) > A(3)
        // 贪心选择：选C(5学分)，跳过B和A(冲突)，选D
        bool hasC = containsCourseId(result, 3);
        bool hasD = containsCourseId(result, 4);
        bool noA = !containsCourseId(result, 1);
        bool noB = !containsCourseId(result, 2);
        bool noConflicts = validateNoConflicts(result);
        
        if (hasC && hasD && noA && noB && noConflicts && result.size() == 2) {
            cout << "  ✓ 排序策略测试通过（优先级相同，学分高的优先）" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 排序策略测试失败" << endl;
            stats.recordFail("testPriorityStrategyDetailed_SortByCredits");
        }
    }
    
    // 测试：相同优先级和学分，按课程编号排序
    cout << "  测试排序策略: 相同优先级和学分，按课程编号..." << endl;
    {
        vector<Course> idSortTest = {
            Course(5, "课程E", 480, 570, 1, 3, 7),  // ID=5
            Course(3, "课程C", 480, 570, 1, 3, 7),  // ID=3（与E冲突）
            Course(1, "课程A", 480, 570, 1, 3, 7),  // ID=1（与E,C冲突）
            Course(2, "课程B", 600, 690, 1, 3, 7)   // ID=2（不冲突）
        };
        vector<Course> result = scheduler.optimizeSchedule(idSortTest);
        
        // 排序规则：优先级相同(7)，学分相同(3)，按ID排序：E(5) > C(3) > ...
        // 实际排序应该是ID小的在前：1 < 2 < 3 < 5
        // 贪心选择：选A(ID=1)，跳过C和E(冲突)，选B
        bool hasA = containsCourseId(result, 1);
        bool hasB = containsCourseId(result, 2);
        bool noConflicts = validateNoConflicts(result);
        
        if (hasA && hasB && noConflicts && result.size() == 2) {
            cout << "  ✓ ID排序策略测试通过（ID小的优先）" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ ID排序策略测试失败" << endl;
            stats.recordFail("testPriorityStrategyDetailed_SortById");
        }
    }
    
    // 测试：优先级分布验证
    cout << "  测试优先级分布..." << endl;
    {
        // 使用不同星期确保无冲突
        vector<Course> priorityDistribution = {
            Course(1, "优先级10", 480, 570, 1, 3, 10),  // 周一
            Course(2, "优先级9", 480, 570, 2, 3, 9),   // 周二
            Course(3, "优先级8", 480, 570, 3, 3, 8),   // 周三
            Course(4, "优先级7", 480, 570, 4, 3, 7),   // 周四
            Course(5, "优先级6", 480, 570, 5, 3, 6)    // 周五
        };
        vector<Course> result = scheduler.optimizeSchedule(priorityDistribution);
        
        // 这些课程时间不冲突，应该全部选中，且按优先级排序
        bool allSelected = (result.size() == 5);
        bool correctOrder = (result[0].priority == 10 && result[1].priority == 9 && 
                            result[2].priority == 8 && result[3].priority == 7 && 
                            result[4].priority == 6);
        bool noConflicts = validateNoConflicts(result);
        
        if (allSelected && correctOrder && noConflicts) {
            cout << "  ✓ 优先级分布测试通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 优先级分布测试失败" << endl;
            cout << "    选中数量: " << result.size() << ", 期望: 5" << endl;
            stats.recordFail("testPriorityStrategyDetailed_PriorityDistribution");
        }
    }
}

// ========== 测试用例12：大样本性能验证 ==========
void testLargeScalePerformance() {
    cout << "\n--- 测试用例12: 大样本性能验证 ---" << endl;
    
    // 测试1：100门课程
    cout << "  测试1: 100门课程性能测试..." << endl;
    {
        CourseScheduleGreedy scheduler;
        vector<Course> largeCourses;
        for (int i = 1; i <= 100; i++) {
            int day = (i % 7) + 1;
            int start = 480 + ((i * 17) % 12) * 45;  // 分散时间点
            int end = start + 90;
            int credits = (i % 5) + 1;
            int priority = (i % 10) + 1;
            largeCourses.push_back(Course(i, "课程" + to_string(i), start, end, day, credits, priority));
        }
        
        auto startTime = chrono::high_resolution_clock::now();
        vector<Course> result = scheduler.optimizeSchedule(largeCourses);
        auto endTime = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);
        
        bool noConflicts = validateNoConflicts(result);
        cout << "    课程数: 100, 选中: " << result.size() << ", 耗时: " << duration.count() << " ms" << endl;
        
        if (duration.count() < 2000 && noConflicts) {
            cout << "  ✓ 100门课程性能测试通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 100门课程性能测试失败" << endl;
            stats.recordFail("testLargeScalePerformance_100");
        }
    }
    
    // 测试2：100门课程（最大值，代码限制100门）
    cout << "  测试2: 100门课程边界性能测试..." << endl;
    {
        CourseScheduleGreedy scheduler;
        vector<Course> largeCourses;
        // 生成100门课程（最大值）
        for (int i = 1; i <= 100; i++) {
            int day = (i % 7) + 1;
            int start = 480 + ((i * 13) % 16) * 30;
            int end = start + 90;
            int credits = (i % 5) + 1;
            int priority = (i % 10) + 1;
            largeCourses.push_back(Course(i, "课程" + to_string(i), start, end, day, credits, priority));
        }
        
        auto startTime = chrono::high_resolution_clock::now();
        vector<Course> result = scheduler.optimizeSchedule(largeCourses);
        auto endTime = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);
        
        bool noConflicts = validateNoConflicts(result);
        cout << "    课程数: 100(最大值), 选中: " << result.size() << ", 耗时: " << duration.count() << " ms" << endl;
        
        if (duration.count() < 2000 && noConflicts) {
            cout << "  ✓ 100门课程边界性能测试通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 100门课程边界性能测试失败" << endl;
            stats.recordFail("testLargeScalePerformance_100Boundary");
        }
    }
    
    // 测试3：极端密集课程（大量冲突）
    cout << "  测试3: 极端密集课程（大量冲突）..." << endl;
    {
        CourseScheduleGreedy scheduler;
        vector<Course> denseCourses;
        // 所有课程都在同一天同一时间
        for (int i = 1; i <= 50; i++) {
            int credits = (i % 5) + 1;
            int priority = ((51 - i) % 10) + 1;  // 递减优先级
            denseCourses.push_back(Course(i, "课程" + to_string(i), 480, 570, 1, credits, priority));
        }
        
        auto startTime = chrono::high_resolution_clock::now();
        vector<Course> result = scheduler.optimizeSchedule(denseCourses);
        auto endTime = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);
        
        // 所有课程都冲突，应该只选优先级最高的那一门
        bool onlyOneSelected = (result.size() == 1);
        bool highestPriority = (result[0].priority == 10);
        cout << "    课程数: 50(全冲突), 选中: " << result.size() << ", 耗时: " << duration.count() << " ms" << endl;
        
        if (onlyOneSelected && highestPriority && duration.count() < 1000) {
            cout << "  ✓ 极端密集课程测试通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 极端密集课程测试失败" << endl;
            stats.recordFail("testLargeScalePerformance_Dense");
        }
    }
}

// ========== 测试用例13：README场景映射详细验证 ==========
void testReadmeScenarioMapping() {
    cout << "\n--- 测试用例13: README场景映射详细验证 ---" << endl;
    
    CourseScheduleGreedy scheduler;
    
    // 场景1：README中提到的"学生课程偏好列表"
    cout << "  场景1: 学生课程偏好列表输入验证..." << endl;
    {
        // 模拟真实学生选课场景
        vector<Course> studentPreferences = {
            // 必修课（高优先级）
            Course(101, "高等数学", 480, 570, 1, 4, 10),     // 周一上午，4学分，优先级10
            Course(102, "大学物理", 480, 570, 3, 4, 10),     // 周三上午，4学分，优先级10
            // 专业选修课（中高优先级）
            Course(201, "数据结构", 600, 690, 1, 3, 9),      // 周一下午，3学分，优先级9
            Course(202, "算法设计", 600, 690, 3, 3, 9),      // 周三下午，3学分，优先级9
            // 通识课（中优先级）
            Course(301, "大学英语", 540, 630, 2, 2, 7),      // 周二上午，2学分，优先级7
            Course(302, "体育", 780, 870, 2, 1, 6),          // 周二下午，1学分，优先级6
            // 兴趣课（低优先级）
            Course(401, "音乐欣赏", 720, 810, 4, 1, 4),      // 周四中午，1学分，优先级4
            Course(402, "美术鉴赏", 720, 810, 5, 1, 3)       // 周五中午，1学分，优先级3
        };
        
        vector<Course> result = scheduler.optimizeSchedule(studentPreferences);
        bool noConflicts = validateNoConflicts(result);
        int totalCredits = calculateTotalCredits(result);
        int totalPriority = calculateTotalPriority(result);
        
        cout << "    输入: " << studentPreferences.size() << "门课程" << endl;
        cout << "    输出: " << result.size() << "门课程" << endl;
        cout << "    总学分: " << totalCredits << endl;
        cout << "    总优先级: " << totalPriority << endl;
        
        if (noConflicts && result.size() == 8) {  // 这些课程时间不冲突，应该全部选中
            cout << "  ✓ 学生课程偏好列表验证通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 学生课程偏好列表验证失败" << endl;
            stats.recordFail("testReadmeScenarioMapping_StudentPreferences");
        }
    }
    
    // 场景2：验证"无时间冲突"要求
    cout << "  场景2: 无时间冲突要求验证..." << endl;
    {
        vector<Course> conflictScenario = {
            Course(1, "课程A", 480, 600, 1, 3, 10),  // 8:00-10:00
            Course(2, "课程B", 540, 660, 1, 3, 9),   // 9:00-11:00（与A冲突）
            Course(3, "课程C", 660, 780, 1, 3, 8)    // 11:00-13:00（不冲突）
        };
        
        vector<Course> result = scheduler.optimizeSchedule(conflictScenario);
        
        // 验证结果无冲突
        bool noConflicts = validateNoConflicts(result);
        // 验证选择了最优组合（A和C）
        bool hasA = containsCourseId(result, 1);
        bool hasC = containsCourseId(result, 3);
        bool noB = !containsCourseId(result, 2);
        
        if (noConflicts && hasA && hasC && noB && result.size() == 2) {
            cout << "  ✓ 无时间冲突要求验证通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 无时间冲突要求验证失败" << endl;
            stats.recordFail("testReadmeScenarioMapping_NoConflict");
        }
    }
    
    // 场景3：验证"优先级最高"要求
    cout << "  场景3: 优先级最高要求验证..." << endl;
    {
        vector<Course> priorityScenario = {
            Course(1, "高优先级", 480, 570, 1, 2, 10),
            Course(2, "中优先级", 480, 570, 1, 5, 7),   // 学分更高但优先级低
            Course(3, "另一高优先级", 600, 690, 1, 3, 9)  // 不冲突
        };
        
        vector<Course> result = scheduler.optimizeSchedule(priorityScenario);
        
        // 贪心策略应该选课程1（优先级10）而不是课程2（优先级7）
        bool hasHighPriority = containsCourseId(result, 1);
        bool hasAnotherHigh = containsCourseId(result, 3);
        bool noMediumPriority = !containsCourseId(result, 2);
        bool noConflicts = validateNoConflicts(result);
        
        if (hasHighPriority && hasAnotherHigh && noMediumPriority && noConflicts) {
            cout << "  ✓ 优先级最高要求验证通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 优先级最高要求验证失败" << endl;
            stats.recordFail("testReadmeScenarioMapping_HighestPriority");
        }
    }
    
    // 场景4：验证"冲突检测逻辑"要求
    cout << "  场景4: 冲突检测逻辑验证..." << endl;
    {
        // 测试各种冲突类型
        bool allTestsPass = true;
        
        // 4.1 完全重叠
        Course c1(1, "A", 480, 600, 1, 3, 8);
        Course c2(2, "B", 480, 600, 1, 3, 8);
        if (!scheduler.hasTimeConflict(c1, c2)) allTestsPass = false;
        
        // 4.2 部分重叠
        Course c3(3, "C", 480, 570, 1, 3, 8);
        Course c4(4, "D", 540, 630, 1, 3, 8);
        if (!scheduler.hasTimeConflict(c3, c4)) allTestsPass = false;
        
        // 4.3 包含关系
        Course c5(5, "E", 480, 660, 1, 3, 8);
        Course c6(6, "F", 540, 600, 1, 3, 8);
        if (!scheduler.hasTimeConflict(c5, c6)) allTestsPass = false;
        
        // 4.4 不同星期不冲突
        Course c7(7, "G", 480, 600, 1, 3, 8);
        Course c8(8, "H", 480, 600, 2, 3, 8);
        if (scheduler.hasTimeConflict(c7, c8)) allTestsPass = false;
        
        // 4.5 相邻时间不冲突
        Course c9(9, "I", 480, 570, 1, 3, 8);
        Course c10(10, "J", 570, 660, 1, 3, 8);
        if (scheduler.hasTimeConflict(c9, c10)) allTestsPass = false;
        
        if (allTestsPass) {
            cout << "  ✓ 冲突检测逻辑验证通过（5种冲突类型）" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 冲突检测逻辑验证失败" << endl;
            stats.recordFail("testReadmeScenarioMapping_ConflictDetection");
        }
    }
    
    // 场景5：完整README场景映射
    cout << "  场景5: 完整README场景映射..." << endl;
    {
        // 完全按照README描述的场景
        vector<Course> readmeScenario = {
            // 课程编号、时间、学分、兴趣优先级
            Course(1001, "高等数学", 480, 570, 1, 4, 9),
            Course(1002, "线性代数", 600, 690, 1, 3, 7),
            Course(1003, "数据结构", 480, 570, 2, 3, 10),
            Course(1004, "计算机网络", 600, 690, 2, 3, 8),
            Course(1005, "操作系统", 480, 570, 3, 3, 9),
            Course(1006, "数据库原理", 540, 630, 1, 3, 6)  // 与数学冲突
        };
        
        vector<Course> result = scheduler.optimizeSchedule(readmeScenario);
        
        // 验证输出符合README要求
        bool noConflicts = validateNoConflicts(result);
        int totalPriority = calculateTotalPriority(result);
        // 期望：数据结构(10) + 数学(9) + OS(9) + 计网(8) + 线代(7) = 43
        int expectedPriority = 10 + 9 + 9 + 8 + 7;
        bool correctSelection = !containsCourseId(result, 1006);  // 数据库被跳过
        
        cout << "    选中课程数: " << result.size() << endl;
        cout << "    总优先级: " << totalPriority << " (期望: " << expectedPriority << ")" << endl;
        
        if (noConflicts && totalPriority == expectedPriority && correctSelection) {
            cout << "  ✓ 完整README场景映射验证通过" << endl;
            stats.recordPass();
        } else {
            cout << "  ✗ 完整README场景映射验证失败" << endl;
            stats.recordFail("testReadmeScenarioMapping_FullScenario");
        }
    }
}

// ========== 主函数 ==========
int main() {
    cout << "========================================" << endl;
    cout << "    课程表优化功能自动化测试" << endl;
    cout << "========================================" << endl;
    cout << "测试内容：" << endl;
    cout << "1. 基本功能测试" << endl;
    cout << "2. 冲突检测逻辑测试" << endl;
    cout << "3. 贪心算法优先级测试" << endl;
    cout << "4. 学分最大化测试" << endl;
    cout << "5. 复杂场景测试" << endl;
    cout << "6. 边界条件测试" << endl;
    cout << "7. 输入验证测试" << endl;
    cout << "8. 性能测试（50门）" << endl;
    cout << "9. README题目要求验证" << endl;
    cout << "10. 复杂场景测试（多维度冲突）" << endl;
    cout << "11. 优先级策略详细验证" << endl;
    cout << "12. 大样本性能验证（100/200门）" << endl;
    cout << "13. README场景映射详细验证" << endl;
    cout << "========================================" << endl;
    
    // 执行所有测试
    testBasicFunctionality();
    testConflictDetection();
    testGreedyPriority();
    testCreditMaximization();
    testComplexScenario();
    testEdgeCases();
    testInputValidation();
    testPerformance();
    testReadmeRequirements();
    testComplexScenariosAdvanced();
    testPriorityStrategyDetailed();
    testLargeScalePerformance();
    testReadmeScenarioMapping();
    
    // 输出测试报告
    stats.printSummary();
    
    // 返回测试结果
    return stats.failedTests > 0 ? 1 : 0;
}
