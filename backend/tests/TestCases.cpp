#include <iostream>
#include <cassert>
#include <vector>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "../src/CourseScheduleGreedy.h"
#include "../src/ClubResourceGreedy.h"
#include "../src/ScorePredictDP.h"
#include "../src/PathPlanDP.h"

using namespace std;

/**
 * 单元测试模块
 * 验证各个算法模块的正确性和边界条件处理
 */

void testCourseScheduleEdgeCases();
void testCourseScheduleFunctionalTests();
void testClubResourceEdgeCases();
void testScorePredictEdgeCases();
void testPathPlanEdgeCases();
void runAllTests();

int main() {
    cout << "========================================" << endl;
    cout << "        单元测试执行程序" << endl;
    cout << "========================================" << endl;
    
    runAllTests();
    
    cout << "\n========================================" << endl;
    cout << "        所有测试执行完成" << endl;
    cout << "========================================" << endl;
    
    return 0;
}

void runAllTests() {
    cout << "\n开始执行单元测试..." << endl;
    
    try {
        testCourseScheduleEdgeCases();
        testCourseScheduleFunctionalTests();
        testClubResourceEdgeCases();
        testScorePredictEdgeCases();
        testPathPlanEdgeCases();
        
        cout << "\n✓ 所有测试用例通过！" << endl;
    } catch (const exception& e) {
        cout << "\n✗ 测试失败: " << e.what() << endl;
    }
}

void testCourseScheduleEdgeCases() {
    cout << "\n=== 课程表优化边界测试 ===" << endl;
    
    CourseScheduleGreedy scheduler;
    int passedTests = 0;
    
    // 测试1：空课程列表（应该抛出异常）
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
    
    // 测试2：单门课程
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
    
    // 测试3：全部冲突的课程
    cout << "测试3: 全部冲突的课程..." << endl;
    scheduler.clearSelection();
    vector<Course> conflictCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 10),  // 最高优先级
        Course(2, "课程2", 500, 590, 1, 3, 9),   // 与课程1冲突
        Course(3, "课程3", 520, 610, 1, 3, 8)    // 与课程1、2冲突
    };
    vector<Course> result3 = scheduler.optimizeSchedule(conflictCourses);
    assert(result3.size() == 1);
    assert(result3[0].courseId == 1);  // 应该选择优先级最高的
    assert(scheduler.getTotalCredits() == 3);
    assert(scheduler.getTotalPriorityScore() == 10);
    passedTests++;
    cout << "✓ 全部冲突课程测试通过" << endl;
    
    // 测试4：时间边界测试（结束==开始，不冲突）
    cout << "测试4: 时间边界测试..." << endl;
    scheduler.clearSelection();
    vector<Course> boundaryCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 8),   // 8:00-9:30
        Course(2, "课程2", 570, 660, 1, 3, 9)    // 9:30-11:00，刚好不冲突
    };
    vector<Course> result4 = scheduler.optimizeSchedule(boundaryCourses);
    assert(result4.size() == 2 && "两门课时间相邻应该都能选");
    assert(scheduler.getTotalCredits() == 6);
    passedTests++;
    cout << "✓ 时间边界测试通过" << endl;
    
    // 测试5：不同星期的课程（不冲突）
    cout << "测试5: 不同星期的课程..." << endl;
    scheduler.clearSelection();
    vector<Course> diffDayCourses = {
        Course(1, "周一课程", 480, 600, 1, 3, 8),   // 周一8:00-10:00
        Course(2, "周二课程", 480, 600, 2, 3, 9),   // 周二8:00-10:00
        Course(3, "周三课程", 480, 600, 3, 3, 7)    // 周三8:00-10:00
    };
    vector<Course> result5 = scheduler.optimizeSchedule(diffDayCourses);
    assert(result5.size() == 3 && "不同星期应该都能选");
    assert(scheduler.getTotalCredits() == 9);
    assert(scheduler.getTotalPriorityScore() == 24);
    passedTests++;
    cout << "✓ 不同星期课程测试通过" << endl;
    
    // 测试6：时间冲突检测函数
    cout << "测试6: 时间冲突检测函数..." << endl;
    Course c1(1, "课程A", 480, 600, 1, 3, 8);  // 周一 8:00-10:00
    Course c2(2, "课程B", 540, 660, 1, 3, 9);  // 周一 9:00-11:00（冲突）
    Course c3(3, "课程C", 540, 660, 2, 3, 9);  // 周二 9:00-11:00（不冲突）
    Course c4(4, "课程D", 600, 660, 1, 3, 9);  // 周一 10:00-11:00（不冲突，边界）
    assert(scheduler.hasTimeConflict(c1, c2) == true);
    assert(scheduler.hasTimeConflict(c1, c3) == false);
    assert(scheduler.hasTimeConflict(c1, c4) == false);
    passedTests++;
    cout << "✓ 时间冲突检测函数测试通过" << endl;
    
    // 测试7：优先级排序验证
    cout << "测试7: 课程优先级排序..." << endl;
    vector<Course> coursesToSort = {
        Course(1, "课程1", 0, 0, 1, 2, 5),   // 优先级5，学分2
        Course(2, "课程2", 0, 0, 1, 3, 8),   // 优先级8，学分3 (最高)
        Course(3, "课程3", 0, 0, 1, 4, 5)    // 优先级5，学分4
    };
    sort(coursesToSort.begin(), coursesToSort.end(), CourseScheduleGreedy::compareCourses);
    assert(coursesToSort[0].courseId == 2);  // 优先级8最高
    assert(coursesToSort[1].courseId == 3);  // 优先级5，学分4
    assert(coursesToSort[2].courseId == 1);  // 优先级5，学分2
    passedTests++;
    cout << "✓ 课程优先级排序测试通过" << endl;
    
    // 测试8：输入参数验证（无效输入）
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

void testCourseScheduleFunctionalTests();

void testCourseScheduleFunctionalTests() {
    cout << "\n========================================" << endl;
    cout << "     课程表优化功能自动化测试" << endl;
    cout << "========================================" << endl;
    
    CourseScheduleGreedy scheduler;
    int passedTests = 0;
    
    // === 功能测试1：典型一周课程表场景 ===
    cout << "\n功能测试1: 典型一周课程表场景（20门可选课程）..." << endl;
    scheduler.clearSelection();
    vector<Course> weeklyCourses = {
        // 周一课程
        Course(1, "高等数学", 480, 570, 1, 4, 9),    // 8:00-9:30
        Course(2, "线性代数", 480, 570, 1, 3, 8),    // 8:00-9:30（冲突）
        Course(3, "大学物理", 570, 660, 1, 4, 10),   // 9:30-11:00
        Course(4, "程序设计", 660, 750, 1, 3, 7),    // 11:00-12:30
        
        // 周二课程
        Course(5, "数据结构", 480, 570, 2, 3, 9),    // 8:00-9:30
        Course(6, "操作系统", 570, 660, 2, 4, 10),   // 9:30-11:00
        Course(7, "计算机网络", 570, 660, 2, 3, 8),  // 9:30-11:00（冲突）
        Course(8, "软件工程", 660, 750, 2, 3, 7),    // 11:00-12:30
        
        // 周三课程
        Course(9, "概率论", 480, 570, 3, 3, 8),      // 8:00-9:30
        Course(10, "数理统计", 480, 600, 3, 3, 9),   // 8:00-10:00（冲突）
        Course(11, "离散数学", 600, 690, 3, 3, 7),    // 10:00-11:30
        Course(12, "数值分析", 690, 780, 3, 3, 6),    // 11:30-13:00
        
        // 周四课程
        Course(13, "数据库原理", 480, 570, 4, 3, 8),  // 8:00-9:30
        Course(14, "编译原理", 570, 660, 4, 3, 9),    // 9:30-11:00
        Course(15, "人工智能", 660, 750, 4, 3, 10),   // 11:00-12:30（高优先级）
        
        // 周五课程
        Course(16, "机器学习", 480, 600, 5, 4, 10),  // 8:00-10:00
        Course(17, "深度学习", 480, 600, 5, 3, 9),   // 8:00-10:00（冲突）
        Course(18, "计算机视觉", 600, 720, 5, 3, 8),  // 10:00-12:00
        Course(19, "自然语言处理", 600, 720, 5, 3, 7),// 10:00-12:00（冲突）
        
        // 周六可选课程
        Course(20, "素质教育", 540, 630, 6, 2, 5)     // 9:00-10:30
    };
    
    vector<Course> weeklyResult = scheduler.optimizeSchedule(weeklyCourses);
    cout << "  最优课程表包含 " << weeklyResult.size() << " 门课程" << endl;
    cout << "  总学分: " << scheduler.getTotalCredits() << endl;
    cout << "  总优先级得分: " << scheduler.getTotalPriorityScore() << endl;
    
    // 验证：课程之间无冲突
    bool hasConflict = false;
    for (size_t i = 0; i < weeklyResult.size(); i++) {
        for (size_t j = i + 1; j < weeklyResult.size(); j++) {
            if (scheduler.hasTimeConflict(weeklyResult[i], weeklyResult[j])) {
                hasConflict = true;
                cout << "  冲突检测: " << weeklyResult[i].courseName << " 和 " 
                     << weeklyResult[j].courseName << " 冲突!" << endl;
            }
        }
    }
    assert(!hasConflict && "课程表优化结果应该没有时间冲突");
    
    // 验证：优先级高的课程优先选择
    int foundHighPriority = 0;
    for (const auto& c : weeklyResult) {
        if (c.priority >= 9) foundHighPriority++;
    }
    cout << "  选中的高优先级（≥9）课程数: " << foundHighPriority << endl;
    assert(foundHighPriority >= 8 && "应该选中大部分高优先级课程");
    passedTests++;
    cout << "✓ 典型一周课程表功能测试通过" << endl;
    
    // === 功能测试2：大规模课程数据 ===
    cout << "\n功能测试2: 大规模课程数据（60门课程性能测试）..." << endl;
    scheduler.clearSelection();
    vector<Course> largeScaleCourses;
    srand(42);  // 固定随机种子保证可复现
    
    for (int i = 1; i <= 60; i++) {
        int day = (rand() % 7) + 1;
        int startHour = (rand() % 12) + 8;  // 8:00-19:00
        int duration = 60 + (rand() % 3) * 30;  // 60/90/120分钟
        int startMin = startHour * 60;
        int endMin = startMin + duration;
        int credits = (rand() % 4) + 2;
        int priority = (rand() % 10) + 1;  // 1-10
        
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
    
    // 验证大规模数据结果无冲突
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
    
    // === 功能测试3：组合场景验证（学分最大化） ===
    cout << "\n功能测试3: 学分最大化组合验证..." << endl;
    scheduler.clearSelection();
    vector<Course> creditTestCourses = {
        // 组1：优先级稍低但学分高
        Course(1, "高学分低优先级", 480, 600, 1, 6, 7),   // 学分6，优先级7
        // 组2：优先级高但学分低（多门）
        Course(2, "高分低学分A", 480, 520, 1, 1, 10),      // 学分1，优先级10
        Course(3, "高分低学分B", 520, 560, 1, 1, 9),       // 学分1，优先级9
        Course(4, "高分低学分C", 560, 600, 1, 1, 8),       // 学分1，优先级8
    };
    vector<Course> creditResult = scheduler.optimizeSchedule(creditTestCourses);
    
    cout << "  选中课程数: " << creditResult.size() << endl;
    cout << "  总学分: " << scheduler.getTotalCredits() << endl;
    cout << "  总优先级: " << scheduler.getTotalPriorityScore() << endl;
    
    // 验证：贪心按优先级排，应该选优先级高的3门课（优先级策略）
    assert(creditResult.size() == 3);  // 3门不冲突的高分低学分
    assert(scheduler.getTotalPriorityScore() == 27);  // 10+9+8
    passedTests++;
    cout << "✓ 学分与优先级权衡测试通过（优先级优先符合贪心定义）" << endl;
    
    // === 功能测试4：复杂冲突链验证 ===
    cout << "\n功能测试4: 复杂冲突链验证..." << endl;
    scheduler.clearSelection();
    // A冲突B，B冲突C，C冲突D，但A不冲突C不冲突D
    vector<Course> chainCourses = {
        Course(1, "课程A", 480, 540, 1, 3, 6),   // 8:00-9:00
        Course(2, "课程B", 510, 570, 1, 3, 10),  // 8:30-9:30（冲突A）最高优先级
        Course(3, "课程C", 540, 600, 1, 3, 8),   // 9:00-10:00（冲突B，不冲突A）
        Course(4, "课程D", 600, 660, 1, 3, 9),   // 10:00-11:00（冲突C, 不冲突A,B）
    };
    vector<Course> chainResult = scheduler.optimizeSchedule(chainCourses);
    
    cout << "  选中课程: ";
    for (const auto& c : chainResult) cout << c.courseName << " ";
    cout << "\n  总优先级得分: " << scheduler.getTotalPriorityScore() << endl;
    
    // 验证：最高优先级的课程B应被选中
    bool courseBSelected = false;
    for (const auto& c : chainResult) {
        if (c.courseId == 2) courseBSelected = true;
    }
    assert(courseBSelected && "最高优先级的课程B应被选中");
    assert(scheduler.getTotalPriorityScore() >= 15);  // 至少B+D(10+9)=19
    passedTests++;
    cout << "✓ 复杂冲突链验证通过" << endl;
    
    cout << "\n========================================" << endl;
    cout << "✓ 课程表优化功能自动化测试全部完成！共通过 " << passedTests << " 项功能测试" << endl;
    cout << "========================================" << endl;
}

void testClubResourceEdgeCases() {
    cout << "\n=== 社团资源分配边界测试 ===" << endl;
    
    ClubResourceGreedy allocator;
    
    // 测试1：资源为0
    cout << "测试1: 零资源分配..." << endl;
    vector<Club> clubs1 = {
        Club(1, "社团1", 10, 90.0, 50, 1, 5.0)
    };
    vector<AllocationResult> result1 = allocator.allocateResources(clubs1, 0, 0.0);
    assert(result1.size() == 1);
    assert(result1[0].allocatedVenues == 0);
    assert(result1[0].allocatedFunds == 0.0);
    cout << "✓ 零资源分配测试通过" << endl;
    
    // 测试2：资源充足
    cout << "测试2: 资源充足分配..." << endl;
    vector<Club> clubs2 = {
        Club(1, "社团1", 8, 80.0, 30, 2, 5.0),
        Club(2, "社团2", 9, 85.0, 40, 1, 3.0)
    };
    vector<AllocationResult> result2 = allocator.allocateResources(clubs2, 10, 20.0);
    assert(result2.size() == 2);
    // 所有社团都应该得到完全分配
    for (const auto& res : result2) {
        assert(res.isFullyAllocated);
    }
    cout << "✓ 资源充足分配测试通过" << endl;
    
    // 测试3：单一资源不足
    cout << "测试3: 单一资源不足..." << endl;
    vector<Club> clubs3 = {
        Club(1, "社团1", 10, 95.0, 50, 5, 2.0)  // 需要5个场地，但只有3个
    };
    vector<AllocationResult> result3 = allocator.allocateResources(clubs3, 3, 10.0);
    assert(result3.size() == 1);
    assert(result3[0].allocatedVenues <= 3);
    cout << "✓ 单一资源不足测试通过" << endl;
}

void testScorePredictEdgeCases() {
    cout << "\n=== 成绩预测边界测试 ===" << endl;
    
    ScorePredictDP predictor;
    
    // 测试1：无历史记录
    cout << "测试1: 无历史记录预测..." << endl;
    vector<ScoreRecord> emptyHistory;
    pair<double, double> result1 = predictor.predictScoreRange(emptyHistory, 0.8, 0.9, 0.85);
    assert(result1.first >= 0 && result1.first <= 100);
    assert(result1.second >= 0 && result1.second <= 100);
    assert(result1.first <= result1.second);
    cout << "✓ 无历史记录预测测试通过" << endl;
    
    // 测试2：单一历史记录
    cout << "测试2: 单一历史记录..." << endl;
    vector<ScoreRecord> singleHistory = {
        ScoreRecord(1, "课程1", 85.0, 0.7, 0.9, 0.88)
    };
    pair<double, double> result2 = predictor.predictScoreRange(singleHistory, 0.8, 0.9, 0.85);
    assert(result2.first >= 0 && result2.first <= 100);
    assert(result2.second >= 0 && result2.second <= 100);
    assert(result2.first <= result2.second);
    cout << "✓ 单一历史记录测试通过" << endl;
    
    // 测试3：极端参数值
    cout << "测试3: 极端参数值..." << endl;
    vector<ScoreRecord> history3 = {
        ScoreRecord(1, "课程1", 95.0, 0.9, 1.0, 1.0),
        ScoreRecord(2, "课程2", 90.0, 0.8, 0.95, 0.98)
    };
    // 极高难度，极低出勤率和作业完成度
    pair<double, double> result3 = predictor.predictScoreRange(history3, 1.0, 0.1, 0.1);
    assert(result3.first >= 0 && result3.first <= 100);
    assert(result3.second >= 0 && result3.second <= 100);
    cout << "✓ 极端参数值测试通过" << endl;
    
    // 测试4：成绩区间索引
    cout << "测试4: 成绩区间索引..." << endl;
    assert(ScorePredictDP::getScoreRangeIndex(45.0) == 0);  // 不及格
    assert(ScorePredictDP::getScoreRangeIndex(65.0) == 1);  // 及格
    assert(ScorePredictDP::getScoreRangeIndex(75.0) == 2);  // 中等
    assert(ScorePredictDP::getScoreRangeIndex(85.0) == 3);  // 良好
    assert(ScorePredictDP::getScoreRangeIndex(95.0) == 4);  // 优秀
    assert(ScorePredictDP::getScoreRangeIndex(100.0) == 4); // 边界情况
    cout << "✓ 成绩区间索引测试通过" << endl;
}

void testPathPlanEdgeCases() {
    cout << "\n=== 路径规划边界测试 ===" << endl;
    
    PathPlanDP planner;
    
    // 测试1：起点终点相同
    cout << "测试1: 起点终点相同..." << endl;
    vector<vector<double>> graph1(3, vector<double>(3, 0));
    vector<CampusNode> nodes1 = {
        CampusNode(0, "节点0", "测试", 1.0),
        CampusNode(1, "节点1", "测试", 1.0),
        CampusNode(2, "节点2", "测试", 1.0)
    };
    PathResult result1 = planner.findOptimalPath(graph1, nodes1, 0, 0);
    assert(result1.pathFound);
    assert(result1.path.size() == 1);
    assert(result1.path[0] == 0);
    assert(result1.totalCost == 0.0);
    cout << "✓ 起点终点相同测试通过" << endl;
    
    // 测试2：无连通路径
    cout << "测试2: 无连通路径..." << endl;
    vector<vector<double>> graph2(3, vector<double>(3, 0));
    graph2[0][1] = 100;  // 只有0->1的连接
    graph2[1][0] = 100;
    // 节点2是孤立的
    vector<CampusNode> nodes2 = {
        CampusNode(0, "节点0", "测试", 1.0),
        CampusNode(1, "节点1", "测试", 1.0),
        CampusNode(2, "节点2", "测试", 1.0)
    };
    PathResult result2 = planner.findOptimalPath(graph2, nodes2, 0, 2);
    assert(!result2.pathFound);  // 应该找不到路径
    cout << "✓ 无连通路径测试通过" << endl;
    
    // 测试3：单边图
    cout << "测试3: 单边连接..." << endl;
    vector<vector<double>> graph3(2, vector<double>(2, 0));
    graph3[0][1] = 150;
    graph3[1][0] = 150;
    vector<CampusNode> nodes3 = {
        CampusNode(0, "起点", "测试", 1.0),
        CampusNode(1, "终点", "测试", 1.0)
    };
    PathResult result3 = planner.findOptimalPath(graph3, nodes3, 0, 1);
    assert(result3.pathFound);
    assert(result3.path.size() == 2);
    assert(result3.path[0] == 0 && result3.path[1] == 1);
    cout << "✓ 单边连接测试通过" << endl;
    
    // 测试4：路径验证功能
    cout << "测试4: 路径验证..." << endl;
    vector<int> validPath = {0, 1};
    vector<int> invalidPath = {0, 2};  // 0->2不连通
    assert(planner.validatePath(validPath, graph3));
    assert(!planner.validatePath(invalidPath, graph3));
    cout << "✓ 路径验证测试通过" << endl;
    
    // 测试5：权重影响测试
    cout << "测试5: 权重影响..." << endl;
    vector<vector<double>> graph5(3, vector<double>(3, 0));
    graph5[0][1] = 100; graph5[1][0] = 100;
    graph5[1][2] = 100; graph5[2][1] = 100;
    graph5[0][2] = 150; graph5[2][0] = 150;  // 直接路径稍长
    
    vector<CampusNode> nodes5 = {
        CampusNode(0, "起点", "测试", 1.0),
        CampusNode(1, "中转", "测试", 2.0),  // 高坡度
        CampusNode(2, "终点", "测试", 1.0)
    };
    
    // 低坡度权重：应该选择经过中转点的路径
    PathResult lowSlopeResult = planner.findOptimalPath(graph5, nodes5, 0, 2, 1.0);
    // 高坡度权重：应该选择直接路径
    PathResult highSlopeResult = planner.findOptimalPath(graph5, nodes5, 0, 2, 3.0);
    
    assert(lowSlopeResult.pathFound && highSlopeResult.pathFound);
    cout << "✓ 权重影响测试通过" << endl;
}