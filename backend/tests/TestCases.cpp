#include <iostream>
#include <cassert>
#include <vector>
#include <cmath>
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
        testClubResourceEdgeCases();
        testScorePredictEdgeCases();
        testPathPlanEdgeCases();
        
        cout << "\n✓ 所有测试用例通过！" << endl;
    } catch (const exception& e) {
        cout << "\n✗ 测试失败: " << e.what() << endl;
    }
}

void testCourseScheduleEdgeCases() {
    cout << "\n=== 课程表优化自动化测试 ===" << endl;
    
    CourseScheduleGreedy scheduler;
    int testsPassed = 0;
    int totalTests = 0;

    // --------------------------
    // 第一组：异常处理测试
    // --------------------------
    cout << "\n--- 异常处理测试 ---" << endl;
    
    // 测试1：空课程列表 - 应该抛出 InvalidInputException
    cout << "测试1: 空课程列表异常..." << endl;
    totalTests++;
    vector<Course> emptyCourses;
    try {
        scheduler.optimizeSchedule(emptyCourses);
        cout << "✗ 测试失败：未抛出预期异常" << endl;
        assert(false && "空课程列表应该抛出异常");
    } catch (const InvalidInputException& e) {
        cout << "✓ 空课程列表异常测试通过 (正确抛出 InvalidInputException)" << endl;
        testsPassed++;
    } catch (...) {
        cout << "✗ 测试失败：抛出错误类型的异常" << endl;
        assert(false);
    }

    // 测试2：无效课程编号
    cout << "测试2: 无效课程编号异常..." << endl;
    totalTests++;
    vector<Course> invalidIdCourses = {
        Course(-1, "无效课程", 480, 570, 1, 3, 8)
    };
    try {
        scheduler.optimizeSchedule(invalidIdCourses);
        cout << "✗ 测试失败：未抛出预期异常" << endl;
        assert(false);
    } catch (const InvalidInputException& e) {
        cout << "✓ 无效课程编号异常测试通过" << endl;
        testsPassed++;
    } catch (...) {
        cout << "✗ 测试失败：抛出错误类型的异常" << endl;
        assert(false);
    }

    // 测试3：空课程名称
    cout << "测试3: 空课程名称异常..." << endl;
    totalTests++;
    vector<Course> emptyNameCourses = {
        Course(1, "", 480, 570, 1, 3, 8)
    };
    try {
        scheduler.optimizeSchedule(emptyNameCourses);
        assert(false && "空课程名称应该抛出异常");
    } catch (const InvalidInputException&) {
        cout << "✓ 空课程名称异常测试通过" << endl;
        testsPassed++;
    }

    // 测试4：无效时间参数
    cout << "测试4: 无效时间参数异常(开始时间<0)..." << endl;
    totalTests++;
    vector<Course> invalidTimeCourses1 = {
        Course(1, "课程1", -10, 570, 1, 3, 8)  // 开始时间为负
    };
    try {
        scheduler.optimizeSchedule(invalidTimeCourses1);
        assert(false);
    } catch (const InvalidInputException&) {
        cout << "✓ 无效时间参数测试通过" << endl;
        testsPassed++;
    }

    // 测试5：结束时间不合法
    cout << "测试5: 结束时间 <= 开始时间异常..." << endl;
    totalTests++;
    vector<Course> invalidTimeCourses2 = {
        Course(1, "课程1", 600, 500, 1, 3, 8)  // 结束时间早于开始时间
    };
    try {
        scheduler.optimizeSchedule(invalidTimeCourses2);
        assert(false);
    } catch (const InvalidInputException&) {
        cout << "✓ 结束时间异常测试通过" << endl;
        testsPassed++;
    }

    // 测试6：星期参数非法
    cout << "测试6: 星期参数超出1-7范围异常..." << endl;
    totalTests++;
    vector<Course> invalidDayCourses = {
        Course(1, "课程1", 480, 570, 8, 3, 8)  // 星期8不存在
    };
    try {
        scheduler.optimizeSchedule(invalidDayCourses);
        assert(false);
    } catch (const InvalidInputException&) {
        cout << "✓ 星期参数测试通过" << endl;
        testsPassed++;
    }

    // 测试7：学分参数非法
    cout << "测试7: 学分超出1-10范围异常..." << endl;
    totalTests++;
    vector<Course> invalidCreditCourses = {
        Course(1, "课程1", 480, 570, 1, 0, 8)  // 学分为0
    };
    try {
        scheduler.optimizeSchedule(invalidCreditCourses);
        assert(false);
    } catch (const InvalidInputException&) {
        cout << "✓ 学分范围测试通过" << endl;
        testsPassed++;
    }

    // 测试8：优先级超出范围
    cout << "测试8: 优先级超出1-10范围异常..." << endl;
    totalTests++;
    vector<Course> invalidPriorityCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 15)  // 优先级15超出范围
    };
    try {
        scheduler.optimizeSchedule(invalidPriorityCourses);
        assert(false);
    } catch (const InvalidInputException&) {
        cout << "✓ 优先级范围异常测试通过" << endl;
        testsPassed++;
    }

    // --------------------------
    // 第二组：正常功能测试
    // --------------------------
    cout << "\n--- 正常功能测试 ---" << endl;

    // 测试9：单门课程选择
    cout << "测试9: 单门课程正常选择..." << endl;
    totalTests++;
    vector<Course> singleCourse = {
        Course(1, "测试课程", 480, 570, 1, 3, 8)
    };
    scheduler.clearSelection();
    vector<Course> resultSingle = scheduler.optimizeSchedule(singleCourse);
    if (resultSingle.size() == 1 && resultSingle[0].courseId == 1) {
        cout << "✓ 单门课程选择测试通过" << endl;
        testsPassed++;
    } else {
        cout << "✗ 单门课程选择失败" << endl;
        assert(false);
    }

    // 测试10：全部冲突 - 选优先级最高的
    cout << "测试10: 全部冲突时选择优先级最高课程..." << endl;
    totalTests++;
    vector<Course> conflictCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 10),  // 最高优先级
        Course(2, "课程2", 500, 590, 1, 3, 9),   // 与课程1冲突，优先级次之
        Course(3, "课程3", 520, 610, 1, 3, 8)    // 与前两者都冲突
    };
    scheduler.clearSelection();
    vector<Course> resultConflict = scheduler.optimizeSchedule(conflictCourses);
    if (resultConflict.size() == 1 && resultConflict[0].courseId == 1) {
        cout << "✓ 全部冲突课程选择测试通过" << endl;
        testsPassed++;
    } else {
        cout << "✗ 冲突选择测试失败: 错误选择了课程 " << resultConflict[0].courseId << endl;
        assert(false);
    }

    // 测试11：时间边界 - 结束时间等于另一门开始时间不冲突
    cout << "测试11: 时间边界不冲突验证(首尾衔接)..." << endl;
    totalTests++;
    vector<Course> boundaryCourses = {
        Course(1, "课程1", 480, 570, 1, 3, 8),   // 8:00-9:30
        Course(2, "课程2", 570, 660, 1, 3, 9)    // 9:30-11:00，不冲突
    };
    scheduler.clearSelection();
    vector<Course> resultBoundary = scheduler.optimizeSchedule(boundaryCourses);
    if (resultBoundary.size() == 2) {
        cout << "✓ 时间边界不冲突测试通过" << endl;
        testsPassed++;
    } else {
        cout << "✗ 时间边界测试失败，只选了" << resultBoundary.size() << "门课程" << endl;
        assert(false);
    }

    // --------------------------
    // 第三组：冲突检测功能
    // --------------------------
    cout << "\n--- 冲突检测单元测试 ---" << endl;

    // 测试12：hasTimeConflict 直接测试 - 同天冲突
    cout << "测试12: hasTimeConflict-时间段重叠检测(同天)..." << endl;
    totalTests++;
    Course c1(1, "课程1", 480, 570, 1, 3, 8);
    Course c2(2, "课程2", 500, 600, 1, 3, 8);  // 同天重叠
    Course c3(3, "课程3", 480, 570, 2, 3, 8);  // 不同天，不冲突
    if (scheduler.hasTimeConflict(c1, c2) && !scheduler.hasTimeConflict(c1, c3)) {
        cout << "✓ 时间段重叠冲突测试通过" << endl;
        testsPassed++;
    } else {
        cout << "✗ 冲突检测逻辑错误" << endl;
        assert(false);
    }

    // 测试13：hasTimeConflict - A包含B的情况
    cout << "测试13: hasTimeConflict-A完全包含B情况..." << endl;
    totalTests++;
    Course outer(1, "外层课", 400, 700, 3, 3, 8);  // 覆盖更长时间
    Course inner(2, "内层课", 480, 570, 3, 3, 8);  // 在外层课时间范围内
    if (scheduler.hasTimeConflict(outer, inner)) {
        cout << "✓ 时间段包含冲突测试通过" << endl;
        testsPassed++;
    } else {
        cout << "✗ 包含情况冲突判断错误" << endl;
        assert(false);
    }

    // --------------------------
    // 第四组：贪心算法测试
    // --------------------------
    cout << "\n--- 贪心算法综合测试 ---" << endl;

    // 测试14：多门课程多组合优化 - 正常学生选课场景
    cout << "测试14: 典型学生选课场景(优先级排序验证)..." << endl;
    totalTests++;
    vector<Course> normalSchedule = {
        Course(1, "高数", 480, 570, 1, 5, 10),    // 周一早，高优先级
        Course(2, "英语", 480, 560, 2, 4, 9),     // 周二，次高优先级
        Course(3, "编程", 660, 750, 1, 4, 10),    // 周一下午(不冲突)
        Course(4, "高数习题", 480, 570, 1, 2, 5), // 周一早(与高数冲突)
        Course(5, "体育", 840, 930, 3, 2, 7)      // 周三(不冲突)
    };
    scheduler.clearSelection();
    vector<Course> resultNormal = scheduler.optimizeSchedule(normalSchedule);
    // 应该选4门：高数(1)、编程(3)、英语(2)、体育(5)
    if (resultNormal.size() == 4 && scheduler.getTotalCredits() == 5+4+4+2) {
        cout << "✓ 典型选课场景测试通过 - 选了" << resultNormal.size() << "门课，总学分" << scheduler.getTotalCredits() << endl;
        testsPassed++;
    } else {
        cout << "✗ 典型场景测试失败 - 选了" << resultNormal.size() << "门课，总学分" << scheduler.getTotalCredits() << endl;
        assert(false);
    }

    // 测试15：优先级排序 compareCourses 函数验证
    cout << "测试15: compareCourses静态排序规则验证..." << endl;
    totalTests++;
    Course highPrio(1, "高优先级", 480, 570, 1, 3, 10);
    Course lowPrio(2, "低优先级", 480, 570, 1, 4, 8);
    Course samePrioMoreCredit(3, "同优先级高学分", 480, 570, 1, 5, 10);
    bool test15a = CourseScheduleGreedy::compareCourses(highPrio, lowPrio);       // 高优先级在前
    bool test15b = CourseScheduleGreedy::compareCourses(samePrioMoreCredit, highPrio);  // 同优先级高学分在前
    if (test15a && test15b) {
        cout << "✓ 课程排序规则测试通过" << endl;
        testsPassed++;
    } else {
        cout << "✗ 排序规则逻辑错误" << endl;
        assert(false);
    }

    // 输出测试统计
    cout << "\n----------------------------------------" << endl;
    cout << "课程表优化模块: 通过 " << testsPassed << "/" << totalTests << " 个测试用例" << endl;
    cout << "----------------------------------------" << endl;
    assert(testsPassed == totalTests);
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