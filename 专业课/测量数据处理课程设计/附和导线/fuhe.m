% 附合导线网平差计算程序

% 输入文件格式
% 起算数据：点号 X坐标 Y坐标
% 方位角起算数据：起点 终点 方位角（度分秒使用间空格分开）
% 角度观测数据：角号 前视点 测站点 后视点 角度观测值（度分秒间使用空格分开）
% 边长观测数据：边号 后视点 前视点 边长观测值

% 角度观测数据中在已知点上测量的角度观测值前/后视点中需选择一个填写为该已知点（eg：1 A A P1 128 23 39.7）
% 数据间需使用空格隔开，并与代码文件放置于同一文件夹下

%% 清理工作区变量
clear;
clc;

%% 数据读取
fprintf('=== 附和导线网间接平差程序 ===\n');

% 已知点坐标数据
fid = fopen('坐标起算数据.txt', 'r');
if fid == -1
    error('无法打开已知点文件，请检查文件命名与位置是否正确');
end
data_known = textscan(fid, '%s %f %f');
fclose(fid);
point_known = data_known{1}(:)';  % 已知点点名
coord_known = [data_known{2}(:), data_known{3}(:)]';  % 已知点坐标（X, Y）
num_known = length(point_known);
disp(['成功读取', num2str(num_known), '个已知点数据...']);

known_points = struct(); % 构建已知点结构体
for i = 1:num_known
    name = point_known{i};
    known_points.(name).X = coord_known(1, i);
    known_points.(name).Y = coord_known(2, i);
end

% 方位角起算数据
fid = fopen('方位角起算数据.txt', 'r');
if fid == -1
    error('无法打开方位角文件，请检查文件命名与位置是否正确');
end
data_azimuth = textscan(fid, '%s %s %f %f %f');
fclose(fid);
azimuths = struct();
for i = 1:length(data_azimuth{1})
    start_pt = data_azimuth{1}{i};
    end_pt = data_azimuth{2}{i};
    deg = data_azimuth{3}(i);
    min = data_azimuth{4}(i);
    sec = data_azimuth{5}(i);
    azimuth_deg = deg + min/60 + sec/3600;
    azimuths.(start_pt).(end_pt) = azimuth_deg;
end
disp(['成功读取', num2str(length(data_azimuth{1})), '个方位角数据...']);

% 读取角度观测数据
fid = fopen('角度观测数据.txt', 'r');
if fid == -1
    error('无法打开角度观测文件，请检查文件命名与位置是否正确');
end
data_angle = textscan(fid, '%s %s %s %s %f %f %f');
fclose(fid);
num_angle = length(data_angle{1});
angles = struct();
for i = 1:num_angle
    angles(i).id = data_angle{1}{i};
    angles(i).front = data_angle{2}{i};
    angles(i).station = data_angle{3}{i};
    angles(i).back = data_angle{4}{i};
    deg = data_angle{5}(i);
    min = data_angle{6}(i);
    sec = data_angle{7}(i);
    angles(i).value = deg + min/60 + sec/3600;
end
disp(['成功读取', num2str(num_angle), '个角度观测数据...']);

% 读取边长观测数据
fid = fopen('边长观测数据.txt', 'r');
if fid == -1
    error('无法打开边长观测文件，请检查文件命名与位置是否正确');
end
data_side = textscan(fid, '%s %s %s %f');
fclose(fid);
num_side = length(data_side{1});
sides = struct();
for i = 1:num_side
    sides(i).id = data_side{1}{i};
    sides(i).back = data_side{2}{i};
    sides(i).front = data_side{3}{i};
    sides(i).value = data_side{4}(i);
end
disp(['成功读取', num2str(num_side), '条边长观测数据...']);

%% 近似值计算
% 近似方位角
alpha_AC = azimuths.A.C;
alpha_BD = azimuths.B.D;
alpha_CA = alpha_AC + 180;
%AP1
beta1 = angles(1).value;
alpha_AP1 = mod(alpha_CA + beta1 - 180, 360);
%P1P2
beta2 = angles(2).value;
alpha_P1P2 = mod(alpha_AP1 + beta2 - 180, 360);
%P2P3
beta5 = angles(5).value;
alpha_P2P3 = mod(alpha_P1P2 - beta5 + 180, 360);
%P3P4
beta6 = angles(6).value;
alpha_P3P4 = mod(alpha_P2P3 + beta6 - 180, 360);
%P4P6
beta7 = angles(7).value;
alpha_P4P6 = mod(alpha_P3P4 + beta7 - 180, 360);
%P6B
beta11 = angles(11).value;
alpha_P6B = mod(alpha_P4P6 - beta11 + 180, 360);
%P2P5
beta3 = angles(3).value;
alpha_P2P5 = mod(alpha_P1P2 + beta3 - 180, 360);

% 待定点近似坐标
approx_coords = struct();
% P1点近似坐标 (A->P1)
S1 = sides(1).value;
approx_coords.P1.X = known_points.A.X + S1 * cosd(alpha_AP1);
approx_coords.P1.Y = known_points.A.Y + S1 * sind(alpha_AP1);
% P2点近似坐标 (P1->P2)
S2 = sides(2).value;
approx_coords.P2.X = approx_coords.P1.X + S2 * cosd(alpha_P1P2);
approx_coords.P2.Y = approx_coords.P1.Y + S2 * sind(alpha_P1P2);
% P3点近似坐标 (P2->P3)
S3 = sides(3).value;
approx_coords.P3.X = approx_coords.P2.X + S3 * cosd(alpha_P2P3);
approx_coords.P3.Y = approx_coords.P2.Y + S3 * sind(alpha_P2P3);
% P4点近似坐标 (P3->P4)
S4 = sides(4).value;
approx_coords.P4.X = approx_coords.P3.X + S4 * cosd(alpha_P3P4);
approx_coords.P4.Y = approx_coords.P3.Y + S4 * sind(alpha_P3P4);
% P6点近似坐标 (P4->P6)
S5 = sides(5).value;
approx_coords.P6.X = approx_coords.P4.X + S5 * cosd(alpha_P4P6);
approx_coords.P6.Y = approx_coords.P4.Y + S5 * sind(alpha_P4P6);
% P5点近似坐标 (P2->P5)
S6 = sides(6).value;
approx_coords.P5.X = approx_coords.P2.X + S6 * cosd(alpha_P2P5);
approx_coords.P5.Y = approx_coords.P2.Y + S6 * sind(alpha_P2P5);

%% 构建角度误差方程
param_order = {'P1_X', 'P1_Y', 'P2_X', 'P2_Y', 'P3_X', 'P3_Y', 'P4_X', 'P4_Y', 'P5_X', 'P5_Y', 'P6_X', 'P6_Y'};
rho = 180 * 3600 / pi; % 弧度-秒转化常数
n = num_angle + num_side; % 观测值总数
t = length(param_order); % 必要观测数
r = n - t; % 多余观测数
B = zeros(n, t); % 系数矩阵
l = zeros(n, 1); % 常数项向量

% 构建角度误差方程
for i = 1:num_angle % num_angle=12
    point_h = angles(i).back; % 后视点
    point_j = angles(i).station; % 测站点
    point_k = angles(i).front; % 前视点
    
    % 获取近似坐标
    if isfield(known_points, point_k)
        Xk = known_points.(point_k).X;
        Yk = known_points.(point_k).Y;
    else
        Xk = approx_coords.(point_k).X;
        Yk = approx_coords.(point_k).Y;
    end
    if isfield(known_points, point_j)
        Xj = known_points.(point_j).X;
        Yj = known_points.(point_j).Y;
    else
        Xj = approx_coords.(point_j).X;
        Yj = approx_coords.(point_j).Y;
    end
    if isfield(known_points, point_h)
        Xh = known_points.(point_h).X;
        Yh = known_points.(point_h).Y;
    else
        Xh = approx_coords.(point_h).X;
        Yh = approx_coords.(point_h).Y;
    end
    
    % 计算近似边长
    S_jk = sqrt((Xk - Xj)^2 + (Yk - Yj)^2);
    S_jh = sqrt((Xh - Xj)^2 + (Yh - Yj)^2);
    
    % 计算系数
    if ~isfield(known_points, point_j)  % 测站点为待定点
        col_Xj = strcmp(param_order, [point_j, '_X']); % 获取param_order中位置对应的列号
        col_Yj = strcmp(param_order, [point_j, '_Y']);
        B(i, col_Xj) = rho * ((Yk - Yj)/S_jk^2 - (Yh - Yj)/S_jh^2);
        B(i, col_Yj) = -rho * ((Xk - Xj)/S_jk^2 - (Xh - Xj)/S_jh^2);
    end
    if ~isfield(known_points, point_k)  % 前视点为待定点
        col_Xk = strcmp(param_order, [point_k, '_X']);
        col_Yk = strcmp(param_order, [point_k, '_Y']);
        B(i, col_Xk) = -rho * (Yk - Yj)/S_jk^2;
        B(i, col_Yk) = rho * (Xk - Xj)/S_jk^2;
    end
    if ~isfield(known_points, point_h)  % 后视点为待定点
        col_Xh = strcmp(param_order, [point_h, '_X']);
        col_Yh = strcmp(param_order, [point_h, '_Y']);
        B(i, col_Xh) = rho * (Yh - Yj)/S_jh^2;
        B(i, col_Yh) = -rho * (Xh - Xj)/S_jh^2;
    end
    
    % 常数项L
    L = angles(i).value;
    if i == 1
        a_jk = alpha_AC;
    else
        a_jk = mod(atan2d(Yk - Yj, Xk - Xj), 360);
    end
    if i == num_angle
        a_jh = alpha_BD;
    else
        a_jh = mod(atan2d(Yh - Yj, Xh - Xj), 360);
    end
    l_i = L - (a_jh - a_jk);
        l_i = mod(l_i, 360); % 控制结果在0-360°
    if l_i > 180 % 若误差超过180°，取补角
        l_i = l_i - 360;
    end
    l(i) = -l_i * 3600; % 转化为秒
end

%% 构建边长误差方程
for i = 1:num_side
    side = sides(i);
    point_j = side.back; % 后视点
    point_k = side.front; % 前视点
    row = num_angle + i; % 当前误差方程行号
    
    % 获取近似坐标
    if isfield(known_points, point_j)
        Xj = known_points.(point_j).X;
        Yj = known_points.(point_j).Y;
    else
        Xj = approx_coords.(point_j).X;
        Yj = approx_coords.(point_j).Y;
    end
    if isfield(known_points, point_k)
        Xk = known_points.(point_k).X;
        Yk = known_points.(point_k).Y;
    else
        Xk = approx_coords.(point_k).X;
        Yk = approx_coords.(point_k).Y;
    end
    
    % 计算近似边长
    S0 = sqrt((Xk - Xj)^2 + (Yk - Yj)^2);
    
    % 计算系数
    if ~isfield(known_points, point_j)  % j为待定点
        col_Xj = strcmp(param_order, [point_j, '_X']);
        col_Yj = strcmp(param_order, [point_j, '_Y']);
        B(row, col_Xj) = -(Xk - Xj)/S0;
        B(row, col_Yj) = -(Yk - Yj)/S0;
    end
    if ~isfield(known_points, point_k)  % k为待定点
        col_Xk = strcmp(param_order, [point_k, '_X']);
        col_Yk = strcmp(param_order, [point_k, '_Y']);
        B(row, col_Xk) = (Xk - Xj)/S0;
        B(row, col_Yk) = (Yk - Yj)/S0;
    end
    
    % 常数项l
    l(row) = side.value - S0;
end
disp('成功构建误差方程...');

%% 构建权阵
mb = 3; % 测角中误差
P = []; % 权矩阵

% 角度观测值的权
for i = 1:num_angle
    P(i, i) = 1;
end

% 边长观测值的权
for i = 1:num_side
    row = num_angle + i;
    Si = sides(i).value; % 边长
    mS = 2 + 2 * Si * 10E-6; % 测边中误差
    P(row, row) = mb^2 / mS^2;
end
disp('成功构建权矩阵...');

%% 平差计算
Nbb = B' * P * B; % 法方程系数矩阵
W = B' * P * l;
x = Nbb \ W; % 参数改正数

adjusted_coords = struct(); % 存放最终平差坐标
for i = 1:length(param_order)
    [point, coord] = strtok(param_order{i}, '_');
    coord = strrep(coord, '_', '');
    % 计算平差后的坐标
    adjusted_coords.(point).(coord) = approx_coords.(point).(coord) + x(i);
end

%% 精度评定
V = B * x - l; % 观测值改正数
m0 = sqrt((V' * P * V) / r); % 单位权中误差
disp('成功完成平差计算和精度评定...');

%% 结果输出
fid = fopen('附和导线网平差结果.txt', 'w');
fprintf(fid, '=== 附和导线网平差结果 ===\n');
fprintf(fid, '已知点个数: %d个\n', num_known);
fprintf(fid, '已知方位角个数: %d个\n', length(data_azimuth{1}));
fprintf(fid, '角度观测值个数: %d个\n', num_angle );
fprintf(fid, '边长观测值个数: %d个\n', num_side );
fprintf(fid, '单位权中误差: %.4f″\n', m0);

% 待定点坐标平差值
fprintf(fid, '\n===== 待定点坐标平差值（单位：m） =====\n');
fprintf(fid, '点号       X             Y\n');
for point = fieldnames(adjusted_coords)'
    point = point{1};
    fprintf(fid, ' %s %12.3f %12.3f\n', ...
        point, adjusted_coords.(point).X, adjusted_coords.(point).Y);
end

% 观测角平差值与改正数
fprintf(fid, '\n===== 观测角平差值与改正数 =====\n');
fprintf(fid, '角号       平差值      改正数\n');
for i = 1:num_angle
    % 平差值
    adj_deg = angles(i).value + V(i)/3600;
    adj_deg = mod(adj_deg, 360);
    adj_d = floor(adj_deg);
    adj_m = floor((adj_deg - adj_d) * 60);
    adj_s = (adj_deg - adj_d - adj_m/60) * 3600;
    fprintf(fid, ' β%-2d %6d°%2d′%4.1f″ %6.1f″\n', ...
        i, adj_d, adj_m, adj_s, V(i));
end

% 边长平差值与改正数
fprintf(fid, '\n==== 边长平差值与改正数 (单位：m) ====\n');
fprintf(fid, '边号      平差值       改正数\n');
for i = 1:num_side
    side = sides(i);
    v = V(num_angle + i); % 改正数
    adjusted = side.value + v; % 平差值
    fprintf(fid, ' S%s %13.3f %10.3f\n', side.id, adjusted, v);
end
fclose(fid);
disp('平差计算完成，结果已保存至“附和导线网平差结果.txt”');