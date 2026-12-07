#include "Round.h"
#include "Liner.h"
#include "Round_Derived.h"
#include "ZXEC.h"
using namespace std;

bool main()
{
    //第5题
    cout << "========== 第5题 ==========" << endl;
    cout << "========== 测试1：3个点（经典平差）==========" << endl;
    Round R1;
    if (!R1.fileread("data1.txt")) return false;
    R1.Set_robust(false);
    if (!R1.Cal()) return false;
    if (!R1.Resultsave("result1.txt")) return false;
     
    cout << "\n========== 测试2：7个点（经典平差）==========" << endl;
    Round R2;
    if (!R2.fileread("data2.txt")) return false;
    R2.Set_robust(false);
    if (!R2.Cal()) return false;
    if (!R2.Resultsave("result2.txt")) return false;
     
    cout << "\n========== 测试3：7个点（抗差估计）==========" << endl;
    Round R3;
    if (!R3.fileread("data2.txt")) return false;
    R3.Set_robust(true, 0.05);
    if (!R3.Cal()) return false;
    if (!R3.Resultsave("result2_KC005.txt")) return false;

    //第6题
    cout << "========== 第6题 ==========" << endl;
    Liner LL;
    if (!LL.fileread("zx1.txt")) return false;
    if (!LL.Cal()) return false;
    if (!LL.Resultsave("zx1_res.txt")) return false;
    LL.Set_robust(true, 0.01); // 抗差估计
    if (!LL.Cal()) return false;
    if (!LL.Resultsave("zx1_KC001.txt")) return false;

    //第7题
    cout << "========== 第7题 ==========" << endl;
    cout << "========== 测试1：3个点（直接解算）==========" << endl;
    Round r1;
    if (!r1.fileread("data1.txt")) return false;
    r1.Set_robust(false);
    if (!r1.Cal()) return false;
    if (!r1.Resultsave("result1.txt")) return false;
    
    cout << "\n========== 测试2：7个点（经典平差）==========" << endl;
    Round r2;
    if (!r2.fileread("data2.txt")) return false;
    r2.Set_robust(false);
    if (!r2.Cal()) return false;
    if (!r2.Resultsave("result2.txt")) return false;
    
    cout << "\n========== 测试3：7个点（抗差估计）==========" << endl;
    Round r3;
    if (!r3.fileread("data2.txt")) return false;
    r3.Set_robust(true, 0.05);
    if (!r3.Cal()) return false;
    if (!r3.Resultsave("result2_KC005.txt")) return false;
    
    //第8题
    cout << "========== 第8题 ==========" << endl;
    // 输入文件格式 缺少的使用空行
    // m t r
    // B矩阵元素(m × t)
    // G矩阵元素(m × r)[当r > 0时]
    // L向量元素(m × 1)
    // D_Delta矩阵元素(m × m)
    // D_S矩阵元素(r × r)[当r > 0时]
    cout << "简单线性回归问题的测试" << endl;
    ZXEC zxec;
    zxec.readData("data_ZXEC.txt");
    zxec.solve();
    zxec.printResult();
    zxec.saveResult("result_ZXEC.txt");
    return true;
}