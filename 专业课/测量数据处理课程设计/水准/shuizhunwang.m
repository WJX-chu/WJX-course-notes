% 水准网间接平差计算

% 输入文件格式
% 已知点:点号 高程
% 观测数据:起点 终点 高差观测值 测段距离
% 待评定精度测段:起点 终点
% 注意：点号、起点、终点只能为纯数字形式，数据间需使用空格隔开，并与代码文件放置于同一文件夹下

%% 清理工作区变量
clear;
clc;

%% 读取数据
fprintf('=== 水准网间接平差程序 ===\n');

% 已知点
try
    data_known = load('已知点.txt');
    if size(data_known, 2) > 2 % 检查文件格式
        error('已知点文件格式错误，请检查数据格式');
    end
    point_known = data_known(:, 1); % 已知点编号
    H_known = data_known(:, 2); % 已知点高程
    num_known = length(point_known); % 已知点数量
    fprintf('成功读取%d个已知点\n', num_known);
catch ME
    error('%s', ME.message);
end

% 观测数据
try
    data_obs = load('观测数据.txt');
    if size(data_obs, 2) > 4
        error('观测数据文件格式错误，请检查数据格式');
    end
    point_start_obs = data_obs(:, 1); % 起点
    point_end_obs = data_obs(:, 2); % 终点
    h_obs = data_obs(:, 3); % 高差观测值
    S_obs = data_obs(:, 4); % 测段距离
    num_obs = length(point_start_obs); % 观测值数量
    fprintf('成功读取%d条观测记录\n', num_obs);
catch ME
    error('%s', ME.message);
end

% 待评定精度测段
try
    data_eval = load('待评定精度测段.txt');
    if size(data_eval, 2) > 2
        error('待评定精度测段文件格式错误，请检查数据格式');
    end
    point_start_eval = data_eval(:, 1); % 待评定测段起点
    point_end_eval = data_eval(:, 2); % 待评定测段终点
    num_eval = length(point_start_eval); % 待评定测段数量
    fprintf('成功读取%d个待评定测段\n', num_eval);
catch ME
    error('%s', ME.message);
end

%% 确定必要观测数t
point_all = unique([point_start_obs; point_end_obs]); % 筛选所有不重复的点
point_unknown = setdiff(point_all, point_known); % 未知点集合
t = length(point_unknown); % 必要观测数

fprintf('总点数:%d个\n', length(point_all));
fprintf('已知点:%d个\n', num_known);
fprintf('未知点:%d个\n', t);

%% 构建矩阵B和向量l
% 初始化B和l
B = zeros(num_obs, t);
l = zeros(num_obs, 1);

% 创建未知点索引映射表
map_unknown = containers.Map(num2cell(point_unknown), num2cell(1:t));

for i = 1:num_obs
    backward_point = point_start_obs(i); % 后视（起）点
    forward_point = point_end_obs(i); % 前视（终）点
    
    % 检查是否为已知点，并获取其在已知点列表中的位置
    [is_backward_known, idx_m1] = ismember(backward_point, point_known);
    [is_forward_known, idx_m2] = ismember(forward_point, point_known);
    
    % 构建B矩阵
    if ~is_backward_known % 后视点未知
        col_idx = map_unknown(backward_point); % 获取后向点在未知量映射中的列索引
        B(i, col_idx) = -1; % 在系数矩阵的(i, col_idx)位置填入-1
    end
    
    if ~is_forward_known % 前视点未知
        col_idx = map_unknown(forward_point);
        B(i, col_idx) = 1;
    end
    
    % 构建常数项l
    if is_backward_known && is_forward_known
        l(i) = h_obs(i) + H_known(idx_m1) - H_known(idx_m2);
    elseif is_backward_known
        l(i) = h_obs(i) + H_known(idx_m1);
    elseif is_forward_known
        l(i) = h_obs(i) - H_known(idx_m2);
    else
        l(i) = h_obs(i);
    end
end

%% 构建权阵P
C = 100;
P = diag(C ./ S_obs);

%% 平差计算
Nbb = B' * P * B;
X = Nbb \ B' * P * l;
V = B * X - l; % 高差改正数
L = h_obs + V; % 高差平差值

%% 精度评定 
m0 = sqrt(V' * P * V / (num_obs - t)); % 单位权中误差
Qxx = inv(Nbb); % 高程的协因数阵
Qhh = B * Qxx * B'; % 高差的协因数阵

%% 结果输出
fid = fopen('水准网间接平差结果.txt', 'w');
    
fprintf(fid, '== 水准网间接平差结果 ==\n');
fprintf(fid, '观测总数: %d\n', num_obs);
fprintf(fid, '已知点数量: %d\n', num_known);
fprintf(fid, '未知点数量: %d\n', t);
fprintf(fid, '单位权对应测段距离: %.1fm\n', C);
fprintf(fid, '单位权中误差: ±%.2fmm\n', m0*1000);

fprintf(fid, '\n== 平差后各点高程（单位：m）及精度（单位：mm） ==\n');
fprintf(fid, '点号       高程        精度\n');
for i = 1:t
    point_known = point_unknown(i);
    std_dev = m0 * sqrt(Qxx(i, i));
    fprintf(fid, 'SZ%02d %12.3f     %.3f\n', point_known, X(i), std_dev*1000);
end

fprintf(fid, '== 各测段高差改正数及精度（单位：mm） ==\n');
fprintf(fid, '测段      改正数       精度\n');
for i = 1:num_eval
    std_dev = m0 * sqrt(Qhh(i, i));
    fprintf(fid, ' %02d %12.3f      %.3f\n', i, V(i)*1000, std_dev*1000);
end 

disp('平差计算完成，结果已保存至“水准网间接平差结果.txt”');