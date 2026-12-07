clear;
clc;

%% 常量和星历数据
%卫星钟时间(toc时刻，年月日时分秒)
year = 2021;
month = 11;
day = 13;
hour = 2;
minute = 0;
second = 0;
% 创建日期时间对象，秒数增加18秒（GPS时间比UTC时间快18秒）
dt = datetime(year, month, day, hour, minute, second+18);
% GPS起始时间：1980年1月6日00:00:00 UTC
gpsEpoch = datetime(1980, 1, 6, 0, 0, 0);
% 计算时间差并转换为总秒数
totalSeconds = seconds(dt-gpsEpoch);
Tsv = mod(totalSeconds,604800); %GPS周内秒数
sqrtA = .515361308479D+04; %轨道长半轴平方根
toe = .525600000000D+06; %星历的参考时刻
deltan = .396302221864D-08; %平均角速度改正项
M0 = -.934244198495D+00; %平近点角
e = .236372824293D-02; %偏心率
i0 = .985773722095D+00; %轨道倾角
IDOT = .226080845746D-09; %轨道倾角的变率
omega = -.103958699687D+01; %近地点角距
omega0 = -.168822008846D+00; %升交点赤经
omegaDot = -.792925885689D-08; %升交点赤经变化
Cuc = .237300992012D-05; %升交点角距改正项
Cus = .743009150028D-05;
Crc = .250562500000D+03; %轨道半径改正项
Crs = .454375000000D+02;
Cic = -.484287738800D-07; %轨道倾角的改正
Cis = -.447034835815D-07;
radv = 7.29211515e-5; %地球自转角速度
GM = 3.9860047e14; %地球引力常数

%% 计算卫星位置
A = sqrtA^2; %轨道半长轴
n = sqrt(GM/(A^3))+deltan; %平均运动角速度
tk = Tsv-toe; %相对于星历参考历元的时间
Mk = M0+n*tk; %平近点角
Mk = mod(Mk,2*pi);
%偏近点角
E0 = Mk;
while 1
    E = Mk+e*sin(E0);
    delt_E = E-E0;
    delt_E = rem(delt_E,2*pi);
    if abs(delt_E)<1e-12
        break;
    else
        E0 = E;
    end
end
E = mod(E,2*pi);
f = atan2(sqrt(1-e^2)*sin(E),cos(E)-e); %真近点角
u= f + omega; %升交点角距
u = rem(u,2*pi);
%升交角距改正数、向径改正数、轨道倾角改正数
delt_uk = Cuc*cos(2*u)+Cus*sin(2*u);
delt_rk = Crc*cos(2*u)+Crs*sin(2*u);
delt_ik = Cic*cos(2*u)+Cis*sin(2*u);
%改正后的升交点角距、轨道半径、轨道倾角
uk = u+delt_uk;
rk = A*(1-e*cos(E))+delt_rk;
ik = i0+IDOT*tk+delt_ik;
%卫星在轨道平面上的位置
xk = rk*cos(uk);
yk = rk*sin(uk);
%升交点赤经
Lk = omega0+(omegaDot-radv)*tk-radv*toe;
Lk = mod(Lk,2*pi);
%卫星在地心坐标系下的坐标
positionX = xk*cos(Lk)-yk*cos(ik)*sin(Lk);
positionY = xk*sin(Lk)+yk*cos(ik)*cos(Lk);
positionZ = yk*sin(ik);

%% 输出结果
fprintf('指定时刻：%.0f\n',Tsv)
fprintf('卫星位置：%.2f, %.2f, %.2f\n',positionX,positionY,positionZ);