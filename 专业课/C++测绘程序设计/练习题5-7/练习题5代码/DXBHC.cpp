#include "DXBHC.h"
#include <iomanip>

/* 构造函数 */
DXBHC::DXBHC()
{
    n = 0;
    interiorAngles = nullptr;
    adjustedAngles = nullptr;
    azimuths = nullptr;
    angleClosure = 0.0;
    angleClosureLimit = 0.0;
}

/* 析构函数 */
DXBHC::~DXBHC()
{
    delete[] interiorAngles;
    delete[] adjustedAngles;
    delete[] azimuths;
}

// 读取数据文件
// 文件格式：
// 第一行：边数n
// 接下来n行：各内角观测值（度.分秒格式，如120.3045表示120°30′45″）
void DXBHC::readData(string filename) 
{
    ifstream in(filename);
    in >> n;

    // 分配内存
    interiorAngles = new double[n];
    adjustedAngles = new Angle[n];
    azimuths = new double[n];

    // 读取各内角观测值
    for (int i = 0; i < n; i++)
    {
        double angleValue;
        in >> angleValue;
        interiorAngles[i] = angleValue;
    }

    in.close();
}

// 计算角度闭合差
// 闭合导线内角和理论值 = (n-2) * 180°
// 角度闭合差 fβ = Σβ测 - Σβ理
void DXBHC::calcAngleClosure() 
{
    double sum = 0.0;  // 观测内角和（度）

    // 计算观测内角和
    for (int i = 0; i < n; i++) 
    {
        Angle temp;
        temp.setAngleDegree(interiorAngles[i]);
        // 将度.分秒格式转换为秒进行累加
        double dms = temp.getAngleDegree();
        int deg = int(dms);
        double ms = (dms - deg) * 100;
        int min = int(ms);
        double sec = (ms - min) * 100;

        double totalSeconds = deg * 3600 + min * 60 + sec;
        sum += totalSeconds;
    }

    // 角度闭合差（度转秒）
    angleClosure = sum - (n - 2) * 180.0 * 3600.0;

    // 输出观测内角和（度.分秒格式）
    int obsDeg = int(sum / 3600);
    int obsMin = int(fmod(sum, 3600) / 60);
    double obsSec = fmod(sum, 60);

    cout << "\n========== 角度闭合差计算 ==========" << endl;
    cout << "观测内角和: " << obsDeg << "°" << obsMin << "′" << obsSec << "″" << endl;
    cout << "理论内角和: " << (n - 2) * 180.0 << "°" << endl;
    cout << "角度闭合差: " << angleClosure << "″" << endl;
}

// 角度闭合差检验（图根导线限差）
// 图根导线限差：fβ限 = ±40″√n

void DXBHC::checkAngleClosure() 
{
    angleClosureLimit = 40.0 * sqrt(n);
    cout << "\n========== 角度闭合差检验 ==========" << endl;
    cout << "限差要求: ±" << angleClosureLimit << "″" << endl;
}

// 分配角度闭合差（反号平均分配）
// 各角改正数 v = -fβ / n

void DXBHC::distributeAngleError() 
{
    // 计算每个角的改正数（秒转度）
    double cor_sec = -angleClosure / n;

    cout << "\n========== 角度闭合差分配 ==========" << endl;
    cout << "各角改正数:" << cor_sec << "″" << endl;
    cout << "\n平差后各内角值:" << endl;

    for (int i = 0; i < n; i++)
    {
        // 将观测角（度.分秒格式）转换为总秒数
        Angle temp;
        temp.setAngleDegree(interiorAngles[i]);
        double dms = temp.getAngleDegree();
        
        int deg = int(dms);
        double temp_min = (dms - deg) * 100;
        int min = int(temp_min);
        double sec = (temp_min - min) * 100;
        
        // 观测角的总秒数
        double totalSeconds = deg * 3600.0 + min * 60.0 + sec;
        
        // 加上改正数
        double newSeconds = totalSeconds + cor_sec;
        
        // 转换回度.分秒格式（60进制转换）
        int newDeg = int(newSeconds / 3600);
        int newMin = int(fmod(newSeconds, 3600) / 60);
        double newSec = fmod(newSeconds, 60);
        
        // 转换为度.分秒格式数值（供存储）
        double newDMS = newDeg + newMin / 100.0 + newSec / 10000.0;
        adjustedAngles[i].setAngleDegree(newDMS);
        adjustedAngles[i].secDigitNum = 0;  // 输出整数秒
        
        // 输出平差后角度
        cout << "角" << i + 1 << ": " << newDeg << "°" << newMin << "′" 
             << fixed << setprecision(1) << newSec << "″" << endl;
    }
}

// 计算各边坐标方位角
// 起始方位角需从文件读取或假设为已知
// 假设起始边方位角为0°
// 方位角推算公式：α前 = α后 + 180° - β右（内角）

void DXBHC::calcAzimuth()
{
    double startAzimuth = 90; //起始边的坐标方位角设置为90°

    Angle azimuth;
    azimuth.setAngleDegree(startAzimuth);
    azimuths[0] = azimuth.getRadian();

    cout << "\n各边坐标方位角:" << endl;
    cout << "边1:" << azimuth << endl;

    // 推算各边方位角
    for (int i = 1; i <= n; i++) 
    {
        Angle currentAzimuth;
        currentAzimuth.setRadian(azimuths[i - 1]);

        // 使用平差后的内角（内角为左角）
        // α前 = α后 - 180° + β左
        Angle angle180;
        angle180.setAngleDegree(180.0);
        Angle beta = adjustedAngles[i - 1];

        // 计算新方位角
        double newAzimRadian = currentAzimuth.getRadian() - angle180.getRadian() + beta.getRadian();

        // 规范化到 0~2π
        if (newAzimRadian < 0) 
            newAzimRadian += 2 * PI;
        if (newAzimRadian >= 2 * PI)
            newAzimRadian -= 2 * PI;

        if (i < n) 
        {
            azimuths[i] = newAzimRadian;
            Angle newAzim;
            newAzim.setRadian(newAzimRadian);
            cout << "边" << i + 1 << ":" << newAzim << endl;
        }
    }
}

/* 输出结果到文件 */
void DXBHC::outputResult(string filename)
{
    ofstream out(filename);

    out << "========== 导线闭合差平差计算成果 ==========" << endl;
    out << "导线边数： " << n << endl;
    out << "\n观测内角值：" << endl;
    for (int i = 0; i < n; i++)
    {
        Angle temp;
        temp.setAngleDegree(interiorAngles[i]);
        double dms = temp.getAngleDegree();
        int deg = int(dms);
        double temp_min = (dms - deg) * 100;
        int min = int(temp_min);
        double sec = (temp_min - min) * 100;
        // 秒四舍五入取整
        int intSec = int(sec + 0.5);
        if (intSec >= 60) {
            intSec = 0;
            min++;
            if (min >= 60) {
                min = 0;
                deg++;
            }
        }
        out << "  角" << i + 1 << "： " << deg << "°" << min << "′" << intSec << "″" << endl;
    }

    out << "\n角度闭合差： " << angleClosure << "″" << endl;
    out << "角度闭合差限差： ±" << angleClosureLimit << "″" << endl;

    out << "\n平差后内角值：" << endl;
    for (int i = 0; i < n; i++)
    {
        double dms = adjustedAngles[i].getAngleDegree();
        int deg = int(dms);
        double temp_min = (dms - deg) * 100;
        int min = int(temp_min);
        double sec = (temp_min - min) * 100;
        // 秒四舍五入取整
        int intSec = int(sec + 0.5);
        if (intSec >= 60) {
            intSec = 0;
            min++;
            if (min >= 60) {
                min = 0;
                deg++;
            }
        }
        out << "  角" << i + 1 << "： " << deg << "°" << min << "′" << intSec << "″" << endl;
    }

    out << "\n各边坐标方位角：" << endl;
    for (int i = 0; i < n; i++)
    {
        Angle azim;
        azim.setRadian(azimuths[i]);
        double dms = azim.getAngleDegree();
        int deg = int(dms);
        double temp_min = (dms - deg) * 100;
        int min = int(temp_min);
        double sec = (temp_min - min) * 100;
        // 秒四舍五入取整
        int intSec = int(sec + 0.5);
        if (intSec >= 60) {
            intSec = 0;
            min++;
            if (min >= 60) {
                min = 0;
                deg++;
            }
        }
        out << "  边" << i + 1 << "： " << deg << "°" << min << "′" << intSec << "″" << endl;
    }
    out.close();
    cout << "\n计算结果已保存至：" << filename << endl;
}