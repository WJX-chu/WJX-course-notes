% GNSS控制网间接平差计算

% 输入文件格式
% 已知点格式：点号 X坐标 Y坐标 Z坐标
% 基线数据格式：编号 起点 终点 ΔX ΔY ΔZ 协方差矩阵元素(从上到下，从左至右排列)
% 注意：数据间需使用空格隔开，并与代码文件放置于同一文件夹下

%% 清理工作区变量
clear;
clc;

%% 读取数据
fprintf('=== GNSS控制网间接平差程序 ===\n');
% 已知点数据
fid = fopen('已知点.txt', 'r');
if fid == -1 % 存在性检查
    error('无法打开已知点文件，请检查文件命名与位置是否正确');
end
data_known = textscan(fid, '%s %f %f %f'); % 定义格式字符串
fclose(fid); 
point_known = data_known{1}(:)'; %点号
coord_known = [data_known{2}(:), data_known{3}(:), data_known{4}(:)]'; %坐标XYZ
num_known = length(point_known);
disp(['成功读取', num2str(num_known), '个已知点数据...']);

% 基线数据
fid = fopen('基线数据.txt', 'r');
if fid == -1
    error('无法打开基线数据文件，请检查文件命名与位置是否正确');
end
data_baseline = textscan(fid, '%s %s %s %f %f %f %f %f %f %f %f %f %f %f %f');
fclose(fid);
% 解析基线数据
num_baseline = length(data_baseline{1});
baseline = struct(); % 构建结构体
for i = 1:num_baseline
    baseline(i).id = data_baseline{1}{i}; % 编号
    baseline(i).start = data_baseline{2}{i}; % 起点
    baseline(i).end = data_baseline{3}{i}; % 终点
    baseline(i).dX = data_baseline{4}(i); % ΔX
    baseline(i).dY = data_baseline{5}(i); % ΔY
    baseline(i).dZ = data_baseline{6}(i); % ΔZ
    for j = 1:9 % 基线方差-协方差阵
        cov_elements(j) = [data_baseline{6+j}(i)];
    end
    baseline(i).cov = reshape(cov_elements, 3, 3); % 重组为3×3大小矩阵
end
disp(['成功读取', num2str(num_baseline), '条基线数据...']);

%% 初始化平差参数
B = []; % 设计矩阵
l = []; % 常数项向量
P_block= {};
id_baseline = cell(num_baseline, 1); % 基线序号

% 收集所有点并确定未知点
point_all = unique([{baseline.start}, {baseline.end}]);
point_unknown = setdiff(point_all, point_known);
num_point_unknown = length(point_unknown);
num_unknowns = num_point_unknown * 3; % 每个未知点3个坐标未知数

% 创建未知点到索引的映射
map_unknown = containers.Map(point_unknown, 1:num_point_unknown);

%% 构建误差方程
for i = 1:num_baseline
    id_baseline{i} = baseline(i).id;
    point_start = baseline(i).start;
    point_end = baseline(i).end;

    % 初始化设计矩阵行
    X_row = zeros(1, num_unknowns);
    Y_row = zeros(1, num_unknowns);
    Z_row = zeros(1, num_unknowns);

    % 处理起点
    if isKey(map_unknown, point_start) % 检查起点是否在未知点表中存在
            idx = map_unknown(point_start);
            X_row(3 * idx - 2) = -1;
            Y_row(3 * idx - 1) = -1;
            Z_row(3 * idx) = -1;
    end
    % 处理终点
    if isKey(map_unknown, point_end)
            idx = map_unknown(point_end);
            X_row(3 * idx - 2) = 1;
            Y_row(3 * idx - 1) = 1;
            Z_row(3 * idx) = 1;
    end
    
    % 计算常数项l
    X_start = 0; Y_start = 0; Z_start = 0;
    X_end = 0; Y_end = 0; Z_end = 0; 

    if strcmp(point_start, point_known)
        X_start = coord_known(1);
        Y_start = coord_known(2);
        Z_start = coord_known(3);
    end

    if strcmp(point_end, point_known)
        X_end = coord_known(1);
        Y_end = coord_known(2);
        Z_end = coord_known(3);
    end
    
    lx = baseline(i).dX - (X_end - X_start);
    ly = baseline(i).dY - (Y_end - Y_start);
    lz = baseline(i).dZ - (Z_end - Z_start);    
   
    B = [B; X_row; Y_row; Z_row]; % 添加新系数到系数矩阵B底部（从上至下分别为XYZ）
    l = [l; lx; ly; lz];
    P_block{end+1} = baseline(i).cov; % 末尾添加权矩阵分块
end

%% 构建权矩阵
m = 0.05;
% m = input('请输入单位权中误差先验值：');
D = blkdiag(P_block{:}); % 协方差矩阵块对角矩阵
Q = D / power(m,2);
P = inv(Q); % 权矩阵

%% 求解法方程
Nbb = B' * P * B;
U = B' * P * l;
X = Nbb \ U; % 未知数平差值

%% 精度评定
V = B * X - l; % 改正数
r = length(l) - num_unknowns; % 自由度
m0 = sqrt((V' * P * V) / r); % 单位权中误差估值

%% 结果整理
result = struct();
for i = 1:length(point_unknown)
    point = point_unknown{i};
    idx = map_unknown(point);
    result.(point) = struct('X', X(3 * idx - 2), 'Y', X(3 * idx - 1), 'Z', X(3 * idx)); % 提取并储存坐标改正数
end

%% 结果输出
fid = fopen('平差结果.txt', 'w');
fprintf(fid, '=== GNSS控制网间接平差结果 ===\n');
fprintf(fid, '单位权中误差: ±%.3fmm\n', m0*1000);

fprintf(fid, '\n==== 未知点点位坐标 ====\n');
fprintf(fid, ' %s %8s %13s %13s\n', '点位', 'X', 'Y', 'Z');
for i = 1:length(point_unknown)
    point = point_unknown{i};
    coords = result.(point);
    fprintf(fid, ' %s %12.4fm %12.4fm %12.4fm\n', point, coords.X, coords.Y, coords.Z);
end

fprintf(fid, '\n==== 基线向量平差值 ====\n');
fprintf(fid, ' %s %8s %11s %11s\n', '基线编号', 'ΔX', 'ΔY', 'ΔZ');
V_matrix = reshape(V, 3, []); % 按列排列改正数，每列从上至下分别为XYZ的改正数 
for i = 1:num_baseline
    dX_ = baseline(i).dX + V_matrix(1,i); % X=X0+σX
    dY_ = baseline(i).dY + V_matrix(2,i);
    dZ_ = baseline(i).dZ + V_matrix(3,i);
    fprintf(fid, '%-10s %10.4fm %10.4fm %10.4fm', id_baseline{i}, dX_, dY_, dZ_);
    if i<num_baseline
        fprintf(fid, '\n');
    end
end
fclose(fid);
disp('平差计算完成，结果已保存');