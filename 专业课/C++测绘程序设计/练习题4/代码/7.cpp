#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// *********************************水准点类*********************************
class Benchmark {
private:
    string name;      // 点名
    double elevation; // 高程
    double error;     // 高程中误差
    bool isKnown;     // 是否已知点
public:
    Benchmark();
    Benchmark(string n, double e, bool known);
    string getName() const;
    double getElevation() const;
    double getError() const;
    bool getIsKnown() const;
    void setElevation(double e);
    void setError(double e);
};

// 水准点类实现
Benchmark::Benchmark() : name(""), elevation(0.0), error(0.0), isKnown(false) {}

Benchmark::Benchmark(string n, double e, bool known) : name(n), elevation(e), error(0.0), isKnown(known) {}

string Benchmark::getName() const {
    return name;
}

double Benchmark::getElevation() const {
    return elevation;
}

double Benchmark::getError() const {
    return error;
}

bool Benchmark::getIsKnown() const {
    return isKnown;
}

void Benchmark::setElevation(double e) {
    elevation = e;
}

void Benchmark::setError(double e) {
    error = e;
}


// *********************************限差类*********************************
class Tolerance {
private:
    int level; // 水准线路等级
public:
    Tolerance(int l);
    double calculateTolerance(double length) const;
};

// 限差类实现
Tolerance::Tolerance(int l) : level(l) {}

double Tolerance::calculateTolerance(double length) const {
    // 根据水准线路等级计算限差
    switch(level)
    {
        case 1: // 一等水准
            return 2 * sqrt(length);
        case 2: // 二等水准
            return 4 * sqrt(length);
        case 3: // 三等水准
            return 12 * sqrt(length);
        case 4: // 四等水准
            return 20 * sqrt(length);
        default:
            return 30 * sqrt(length);
    }
}

// *********************************测段类*********************************
class Section {
private:
    Benchmark* start;   // 起点指针
    Benchmark* end;     // 终点指针
    double length;      // 测段长度
    double heightDiff;  // 高差
    double correction;  // 高差改正数
public:
    Section(Benchmark* s, Benchmark* e, double len, double hd);
    Benchmark* getStart() const;
    Benchmark* getEnd() const;
    double getLength() const;
    double getHeightDiff() const;
    double getCorrection() const;
    void setCorrection(double c);
    void calculateApproxElevation();
};

// 测段类实现
Section::Section(Benchmark* s, Benchmark* e, double len, double hd) : 
    start(s), end(e), length(len), heightDiff(hd), correction(0.0) {}

Benchmark* Section::getStart() const {
    return start;
}

Benchmark* Section::getEnd() const {
    return end;
}

double Section::getLength() const {
    return length;
}

double Section::getHeightDiff() const {
    return heightDiff;
}

double Section::getCorrection() const {
    return correction;
}

void Section::setCorrection(double c) {
    correction = c;
}

void Section::calculateApproxElevation() {
    // 计算近似高程
    if (start->getIsKnown()) {
        end->setElevation(start->getElevation() + heightDiff);
    } else if (end->getIsKnown()) {
        start->setElevation(end->getElevation() - heightDiff);
    }
}

// *********************************水准线路类*********************************
class LevelingLine {
private:
    int level;                  // 水准线路等级
    int totalPoints;            // 总点数
    int knownPoints;            // 已知高程点数
    int sections;               // 测段数
    vector<Benchmark*> benchmarks;  // 水准点动态数组
    vector<Section*> sectionsList;  // 测段动态数组
    Tolerance tolerance;        // 限差子对象
public:
    LevelingLine(int l);
    ~LevelingLine();
    void setData(); // 直接设置数据的方法
    double calculateClosureError();
    bool checkTolerance(double closureError);
    void distributeCorrection(double closureError);
    void calculateElevations();
    void evaluateAccuracy();
    void outputResults();
};

// 水准线路类实现
LevelingLine::LevelingLine(int l) : level(l), totalPoints(0), knownPoints(0), sections(0), tolerance(l) {}

LevelingLine::~LevelingLine() {
    // 释放内存
    for (auto& bm : benchmarks) {
        delete bm;
    }
    for (auto& sec : sectionsList) {
        delete sec;
    }
}

double LevelingLine::calculateClosureError() {
    // 计算高差闭合差
    double closureError = 0.0;
    double totalHeightDiff = 0.0;
    double knownHeightDiff = 0.0;
    
    // 计算所有测段的高差之和
    for (auto& sec : sectionsList) {
        totalHeightDiff += sec->getHeightDiff();
    }
    
    // 计算已知点之间的高差
    Benchmark* firstKnown = nullptr;
    Benchmark* lastKnown = nullptr;
    
    for (auto& bm : benchmarks) {
        if (bm->getIsKnown()) {
            if (!firstKnown) {
                firstKnown = bm;
            }
            lastKnown = bm;
        }
    }
    
    if (firstKnown && lastKnown) {
        knownHeightDiff = lastKnown->getElevation() - firstKnown->getElevation();
        closureError = totalHeightDiff - knownHeightDiff;
    }
    
    return closureError;
}

bool LevelingLine::checkTolerance(double closureError) {
    // 计算总长度
    double totalLength = 0.0;
    for (auto& sec : sectionsList) {
        totalLength += sec->getLength();
    }
    
    // 计算限差
    double tol = tolerance.calculateTolerance(totalLength);
    
    // 检核闭合差是否在限差范围内
    if (fabs(closureError) <= tol) {
        cout << "闭合差检核通过，限差为: " << tol << "mm，实际闭合差为: " << closureError * 1000 << "mm" << endl;
        return true;
    } else {
        cout << "闭合差检核未通过，限差为: " << tol << "mm，实际闭合差为: " << closureError * 1000 << "mm" << endl;
        return false;
    }
}

void LevelingLine::distributeCorrection(double closureError) {
    // 计算总长度
    double totalLength = 0.0;
    for (auto& sec : sectionsList) {
        totalLength += sec->getLength();
    }
    
    // 分配改正数
    for (auto& sec : sectionsList) {
        double correction = -closureError * (sec->getLength() / totalLength);
        sec->setCorrection(correction);
    }
}

void LevelingLine::calculateElevations() {
    // 计算未知点高程
    
    // 首先找到已知点
    Benchmark* knownPoint = nullptr;
    for (auto& bm : benchmarks) {
        if (bm->getIsKnown()) {
            knownPoint = bm;
            break;
        }
    }
    
    if (!knownPoint) {
        cout << "错误：没有已知点！" << endl;
        return;
    }
    
    // 从已知点开始，按照线路顺序计算所有点的高程
    bool allCalculated;
    do {
        allCalculated = true;
        for (auto& sec : sectionsList) {
            // 检查起点是否已知，如果是，计算终点高程
            if (sec->getStart()->getElevation() != 0 || sec->getStart()->getIsKnown()) {
                double correctedHeightDiff = sec->getHeightDiff() + sec->getCorrection();
                double newElevation = sec->getStart()->getElevation() + correctedHeightDiff;
                if (sec->getEnd()->getElevation() == 0) {
                    sec->getEnd()->setElevation(newElevation);
                    allCalculated = false;
                }
            }
            // 检查终点是否已知，如果是，计算起点高程
            if (sec->getEnd()->getElevation() != 0 || sec->getEnd()->getIsKnown()) {
                double correctedHeightDiff = sec->getHeightDiff() + sec->getCorrection();
                double newElevation = sec->getEnd()->getElevation() - correctedHeightDiff;
                if (sec->getStart()->getElevation() == 0) {
                    sec->getStart()->setElevation(newElevation);
                    allCalculated = false;
                }
            }
        }
    } while (!allCalculated);
}

void LevelingLine::evaluateAccuracy() {
    // 简化的精度评定
    double totalLength = 0.0;
    for (auto& sec : sectionsList) {
        totalLength += sec->getLength();
    }
    
    // 计算每公里高差中误差
    double kmError = 1.0; // 简化处理，实际应根据观测数据计算
    
    // 计算各点的高程中误差
    for (auto& bm : benchmarks) {
        if (!bm->getIsKnown()) {
            bm->setError(kmError * sqrt(totalLength));
        }
    }
}

void LevelingLine::setData() {
    // 添加水准点
    Benchmark* A = new Benchmark("A", 100.000, true);
    Benchmark* B = new Benchmark("B", 0.0, false);
    Benchmark* C = new Benchmark("C", 0.0, false);
    Benchmark* D = new Benchmark("D", 0.0, false);
    Benchmark* E = new Benchmark("E", 0.0, false);
    Benchmark* F = new Benchmark("F", 0.0, false);
    benchmarks.push_back(A);
    benchmarks.push_back(B);
    benchmarks.push_back(C);
    benchmarks.push_back(D);
    benchmarks.push_back(E);
    benchmarks.push_back(F);
    
    // 添加测段
    Section* sec1 = new Section(A, B, 0.0239, -0.2);
    Section* sec2 = new Section(B, C, 0.0212, -0.01);
    Section* sec3 = new Section(C, D, 0.0208, 0.105);
    Section* sec4 = new Section(D, E, 0.0175, 0.2);
    Section* sec5 = new Section(E, F, 0.0171, -0.05);
    Section* sec6 = new Section(F, A, 0.0138, -0.04);
    sectionsList.push_back(sec1);
    sectionsList.push_back(sec2);
    sectionsList.push_back(sec3);
    sectionsList.push_back(sec4);
    sectionsList.push_back(sec5);
    sectionsList.push_back(sec6);
}

void LevelingLine::outputResults() {
    // 输出计算结果
    cout << "\n水准线路计算结果：" << endl;
    cout << "====================================" << endl;
    
    cout << "\n水准点信息：" << endl;
    for (auto& bm : benchmarks) {
        cout << "点名: " << bm->getName() << ", 高程: " << bm->getElevation() << "m";
        if (bm->getIsKnown()) {
            cout << " (已知点)";
        } else {
            cout << " (未知点), 高程中误差: " << bm->getError() << "mm";
        }
        cout << endl;
    }
    
    cout << "\n测段信息：" << endl;
    for (int i = 0; i < sectionsList.size(); i++) {
        Section* sec = sectionsList[i];
        cout << "测段" << i+1 << ": " << sec->getStart()->getName() << " -> " << sec->getEnd()->getName();
        cout << ", 长度: " << sec->getLength() << "km, 高差: " << sec->getHeightDiff() << "m";
        cout << ", 改正数: " << sec->getCorrection() * 1000 << "mm" << endl;
    }
    
    double closureError = calculateClosureError();
    cout << "\n高差闭合差: " << closureError * 1000 << "mm" << endl;
}

// *********************************main函数*********************************
int main() {
    // 设置水准线路等级
    int level = 4;
    
    LevelingLine line(level);
    line.setData(); // 使用直接设置数据的方法
    
    double closureError = line.calculateClosureError();
    if (line.checkTolerance(closureError)) {
        line.distributeCorrection(closureError);
        line.calculateElevations();
        line.evaluateAccuracy();
        line.outputResults();
    } else {
        cout << "闭合差超限，需要重新观测！" << endl;
    }
    
    return 0;
}