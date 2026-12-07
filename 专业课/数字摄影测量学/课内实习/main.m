%% ========== 主程序 main.m ==========
% 实验一：数字影像匹配算法编程实验（SIFT + RANSAC）
clear; clc; close all;

% 1. 读取立体像对（请修改为您的图像路径）
leftImg  = imread('左.jpg');
rightImg = imread('右.jpg');

% 转灰度
leftGray  = rgb2gray(leftImg);
rightGray = rgb2gray(rightImg);

% 2. SIFT特征提取、匹配及RANSAC剔除
[matchPairs, leftPts, rightPts, status] = siftMatchRANSAC(leftGray, rightGray);

% 3. 输出所有检测到的特征点坐标（分别保存左右）
leftAllPts = leftPts.Location;   % N×2 [x, y]
rightAllPts = rightPts.Location;
dlmwrite('sift_points_left.txt', leftAllPts, 'delimiter', ' ', 'precision', 6);
dlmwrite('sift_points_right.txt', rightAllPts, 'delimiter', ' ', 'precision', 6);
fprintf('所有SIFT特征点坐标已保存至 sift_points_left.txt 和 sift_points_right.txt\n');

% 4. 匹配点对坐标（RANSAC前）
if ~isempty(matchPairs)
    leftMatchLocs = leftPts(matchPairs(:,1)).Location;
    rightMatchLocs = rightPts(matchPairs(:,2)).Location;
    matchLocsAll = [leftMatchLocs, rightMatchLocs];  % 四列：x1 y1 x2 y2
    dlmwrite('match_points_before_ransac.txt', matchLocsAll, 'delimiter', '\t', 'precision', 6);
    
    % 5. 内点坐标（RANSAC后）
    inlierIdx = status == 1;
    leftInlierLocs = leftPts(matchPairs(inlierIdx,1)).Location;
    rightInlierLocs = rightPts(matchPairs(inlierIdx,2)).Location;
    matchLocsInlier = [leftInlierLocs, rightInlierLocs];
    dlmwrite('match_points_after_ransac.txt', matchLocsInlier, 'delimiter', '\t', 'precision', 6);
    
    fprintf('匹配点对坐标已保存至 match_before_ransac.txt 和 match_after_ransac.txt\n');
    fprintf('RANSAC前匹配对数：%d，内点数：%d\n', size(matchPairs,1), sum(inlierIdx));
else
    warning('未找到任何匹配对，跳过匹配坐标保存');
end

% 6. 可视化（特征点检测）
figure('Name','SIFT特征点检测');
subplot(1,2,1); imshow(leftImg); hold on;
plot(leftPts.selectStrongest(100));  % 显示前100个最强点
title('左影像SIFT特征点');
subplot(1,2,2); imshow(rightImg); hold on;
plot(rightPts.selectStrongest(100));
title('右影像SIFT特征点');

% 7. 可视化（匹配结果对比）
if ~isempty(matchPairs)
    figure('Name','匹配结果对比');
    subplot(1,2,1);
    showMatchedFeatures(leftImg, rightImg, leftPts(matchPairs(:,1)), ...
                        rightPts(matchPairs(:,2)), 'montage');
    title(['全部匹配 (', num2str(size(matchPairs,1)), ' 对)']);
    
    subplot(1,2,2);
    showMatchedFeatures(leftImg, rightImg, leftPts(matchPairs(inlierIdx,1)), ...
                        rightPts(matchPairs(inlierIdx,2)), 'montage');
    title(['RANSAC内点 (', num2str(sum(inlierIdx)), ' 对)']);
else
    disp('无匹配对，跳过匹配可视化');
end

% SIFT特征提取、匹配，并用RANSAC剔除误匹配
% 输出：
%   matchPairs - N×2 匹配索引对
%   leftPts, rightPts - SIFTPoints对象
%   status - N×1 逻辑向量，true=内点
function [matchPairs, leftPts, rightPts, status] = siftMatchRANSAC(leftGray, rightGray)
    % 1. 提取SIFT特征
    leftPts  = detectSIFTFeatures(leftGray, 'ContrastThreshold', 0.01, 'EdgeThreshold', 10);
    rightPts = detectSIFTFeatures(rightGray, 'ContrastThreshold', 0.01, 'EdgeThreshold', 10);
    
    % 提取描述子
    [leftFeat,  leftPts]  = extractFeatures(leftGray,  leftPts,  'Method', 'SIFT');
    [rightFeat, rightPts] = extractFeatures(rightGray, rightPts, 'Method', 'SIFT');
    
    % 2. 特征匹配
    matchPairs = matchFeatures(leftFeat, rightFeat, 'MaxRatio', 0.6, 'Unique', true);
    
    if isempty(matchPairs)
        status = [];
        return;
    end
    
    % 3. RANSAC剔除
    leftMatchLoc  = leftPts(matchPairs(:,1)).Location;
    rightMatchLoc = rightPts(matchPairs(:,2)).Location;
    
    % 尝试单应性矩阵（适用于平面场景），若失败则尝试基础矩阵
    try
        [~, inlierStatus] = estimateGeometricTransform2D(...
            leftMatchLoc, rightMatchLoc, 'projective', ...
            'MaxDistance', 1.5, 'Confidence', 99.9, 'MaxNumTrials', 2000);
        status = logical(inlierStatus);
    catch
        try
            [~, inlierStatus] = estimateGeometricTransform2D(...
                leftMatchLoc, rightMatchLoc, 'fundamental', ...
                'MaxDistance', 1.0, 'Confidence', 99.9, 'MaxNumTrials', 2000);
            status = logical(inlierStatus);
        catch
            warning('RANSAC失败，所有匹配视为外点');
            status = false(size(matchPairs,1), 1);
        end
    end
end