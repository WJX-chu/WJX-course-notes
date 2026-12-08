clear;
clc;
close all;

%% 初始设置
% 文件输入
centroid_file = 'f:\shuzituxiangchuli_keshe\质心结果.txt';
drift_file = 'f:\shuzituxiangchuli_keshe\累计位移量.txt';

% 参数设置
NEIGHBORHOOD_RADIUS = 50; % 邻域半径
TRACK_LENGTH_THRESHOLD = 50; % 稳定轨迹长度阈值
MAX_FRAMES_GAP = 10; % 允许的最大帧间隔

% 图片像素大小
IMAGE_WIDTH = 256;
IMAGE_HEIGHT = 256;

%% 数据读取与预处理
% 质心数据
fid = fopen(centroid_file, 'r');
header = fgetl(fid); % 跳过表头
% 读取数据
centroid_cell = textscan(fid, '%d %d %f %f', 'CommentStyle', '#');
fclose(fid);

% 合并为矩阵
n_rows = length(centroid_cell{1});
centroid_data = zeros(n_rows, 4);
for i = 1:4
    centroid_data(:, i) = cell2mat(centroid_cell(i));
end

% 累计位移量数据
fid = fopen(drift_file, 'r');
header = fgetl(fid); % 跳过表头
drift_cell = textscan(fid, '%d %f %f', 'CommentStyle', '#');
fclose(fid);

% 合并为矩阵
n_rows = length(drift_cell{1});
drift_data = zeros(n_rows, 3);
for i = 1:3
    drift_data(:, i) = cell2mat(drift_cell(i));
end

%% 图片坐标->平面直角坐标
% 为每个质心点添加对应的累计位移
n_centroid = size(centroid_data, 1);
global_data = zeros(n_centroid, 8); % 预留列用于坐标转换

for i = 1:n_centroid
    frame = centroid_data(i, 1);
    % 查找对应帧的累计位移
    drift_idx = find(drift_data(:, 1) == frame);
    if ~isempty(drift_idx)
        dx = drift_data(drift_idx, 2);
        dy = drift_data(drift_idx, 3);
    else
        dx = 0;
        dy = 0;
    end
    
    % 获取原始图片坐标
    img_x = centroid_data(i, 3);
    img_y = centroid_data(i, 4);
    
    % 转换为平面直角坐标系
    plane_x = img_x;
    plane_y = IMAGE_HEIGHT - img_y;
    
    % 应用累计位移
    plane_x_global = plane_x + dx;
    plane_y_global = plane_y + dy;
    
    % 存储坐标
    global_data(i, 1:6) = [centroid_data(i, 1:2), img_x, img_y, plane_x_global, plane_y_global];
end

%% 坐标归一化
% 获取平面直角坐标范围
x_min = min(global_data(:, 5));
x_max = max(global_data(:, 5));
y_min = min(global_data(:, 6));
y_max = max(global_data(:, 6));

% 坐标归一化到[0, 255]范围
x_range = x_max - x_min;
y_range = y_max - y_min;

% 防止除零
if x_range == 0
    x_range = 1;
end
if y_range == 0
    y_range = 1;
end

% 转换到可视化用的256x256范围
global_data(:, 7) = 0 + (global_data(:, 5) - x_min) / x_range * 255;  % 可视化X
global_data(:, 8) = 0 + (global_data(:, 6) - y_min) / y_range * 255;  % 可视化Y

%% 轨迹生成
% 按帧排序
[~, sorted_idx] = sort(global_data(:, 1));
global_data = global_data(sorted_idx, :);

% 获取所有唯一帧
frames = unique(global_data(:, 1));
n_frames = length(frames);

% 初始化轨迹结构体数组
tracks = struct('track_id', {}, 'points', {});
track_count = 0;

for frame_idx = 1:n_frames
    current_frame = frames(frame_idx);
    % 获取当前帧的所有目标点
    frame_mask = global_data(:, 1) == current_frame;
    frame_points = global_data(frame_mask, [5, 6]); % x_global, y_global
    n_current_points = size(frame_points, 1);
    % 标记哪些点已匹配
    matched = false(n_current_points, 1);
    % 用于存储新的轨迹列表
    new_tracks = struct('track_id', {}, 'points', {});
    new_track_count = 0; 
    % 遍历现有轨迹，查找匹配
    for i = 1:length(tracks)
        track = tracks(i);
        last_point = track.points(end, :);
        last_frame = track.points(end, 1);
        % 检查帧间隔
        if current_frame - last_frame > MAX_FRAMES_GAP
            % 轨迹暂时丢失，保留
            new_track_count = new_track_count + 1;
            new_tracks(new_track_count) = track;
            continue;
        end
        % 查找最近邻
        min_dist = inf;
        best_point_idx = 0;
        for j = 1:n_current_points
            if matched(j)
                continue;
            end
            dist = sqrt((frame_points(j, 1) - last_point(2))^2 + ...
                       (frame_points(j, 2) - last_point(3))^2);
            
            if dist < NEIGHBORHOOD_RADIUS && dist < min_dist
                min_dist = dist;
                best_point_idx = j;
            end
        end
        
        if best_point_idx > 0
            % 匹配成功，更新轨迹
            matched(best_point_idx) = true;
            new_point = [current_frame, frame_points(best_point_idx, 1), frame_points(best_point_idx, 2)];
            track.points = [track.points; new_point];
            
            new_track_count = new_track_count + 1;
            new_tracks(new_track_count) = track;
        else
            % 匹配失败，保留原轨迹
            new_track_count = new_track_count + 1;
            new_tracks(new_track_count) = track;
        end
    end
    
    % 处理未匹配的点，创建新轨迹
    for j = 1:n_current_points
        if ~matched(j)
            track_count = track_count + 1;
            new_track_count = new_track_count + 1;
            new_tracks(new_track_count).track_id = track_count;
            new_tracks(new_track_count).points = [current_frame, frame_points(j, 1), frame_points(j, 2)];
        end
    end
    % 更新轨迹列表
    tracks = new_tracks;
end

% 筛选稳定轨迹
stable_tracks = struct('track_id', {}, 'points', {});
stable_count = 0;
for i = 1:length(tracks)
    track = tracks(i);
    track_length = size(track.points, 1);
    
    if track_length >= TRACK_LENGTH_THRESHOLD
        stable_count = stable_count + 1;
        stable_tracks(stable_count) = track;
    end
end

%% 轨迹图绘制
% 创建单个平面直角坐标系轨迹图窗口
figure('Position', [100, 100, 800, 600], 'Name', '平面直角坐标系完整轨迹图', 'NumberTitle', 'off');
hold on;

% 设置平面直角坐标系
axis equal;
grid on;
set(gca, 'GridLineStyle', '--', 'GridAlpha', 0.3);

% 绘制稳定轨迹
colors = hsv(stable_count);
for i = 1:stable_count
    track = stable_tracks(i);
    points = track.points;
    % 绘制轨迹线
    plot(points(:, 2), points(:, 3), 'Color', colors(i, :), 'LineWidth', 2);
    % 绘制轨迹起点（绿色）和终点（红色）
    scatter(points(1, 2), points(1, 3), 40, [0, 0.7, 0], 'filled', 'Marker', 'o', 'MarkerEdgeColor', 'k', 'LineWidth', 1);
    scatter(points(end, 2), points(end, 3), 40, [0.8, 0, 0], 'filled', 'Marker', 's', 'MarkerEdgeColor', 'k', 'LineWidth', 1);
end

xlabel('平面直角X坐标', 'FontSize', 14, 'FontWeight', 'bold');
ylabel('平面直角Y坐标', 'FontSize', 14, 'FontWeight', 'bold');
title('目标轨迹图', 'FontSize', 16, 'FontWeight', 'bold');

% 图例
if stable_count > 0
    legend({'目标轨迹', '起点', '终点'}, 'Location', 'best', 'FontSize', 11, 'FontWeight', 'bold');
else
    legend({'候选目标点'}, 'Location', 'best', 'FontSize', 11, 'FontWeight', 'bold');
end

% 保存平面直角坐标系轨迹图
print('轨迹图', '-dpng', '-r600'); % 高分辨率保存

%% 结果分析
fprintf('=== 轨迹生成结果 ===\n');
fprintf('总目标点数量: %d\n', n_centroid);
fprintf('轨迹总数: %d\n', length(tracks));
fprintf('稳定轨迹数量: %d\n', stable_count);