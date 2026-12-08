clear; 
clc; 
close all;

%% 初始设置
% 文件输入输出
inputFolder = 'F:\shuzituxiangchuli_keshe\IR_data'; % 输入文件夹
outputFolder = 'F:\shuzituxiangchuli_keshe'; % 输出文件夹

% 参数设置
se = strel('disk', 5); % 结构元素大小（目标直径的1.2~1.5倍）
winSize = 29;  % 局部窗口大小
m = 3; % 调节因子 一般取2-4 值越大检测到的目标越少
minArea = 3; % 最小面积阈值
maxArea = 20; % 最大面积阈值
maxTargets = 1; % 保留目标数量
minDistance = 50; % 目标间最小距离
windowRadius = 15; % 加权质心法窗口半径

%% 预处理
% 获取文件夹中的所有.bmp文件并按数字顺序排序
imageFiles = dir(fullfile(inputFolder, '*.bmp'));
% 提取文件名中的数字并进行自然排序
fileNumbers = zeros(1, length(imageFiles));
for i = 1:length(imageFiles)
    name = imageFiles(i).name;
    numMatch = regexp(name, '\d+', 'match');
    if ~isempty(numMatch)
        maxNum = 0;
        for j = 1:length(numMatch)
            currentNum = str2double(numMatch{j});
            if currentNum > maxNum
                maxNum = currentNum;
            end
        end
        fileNumbers(i) = maxNum;
    else
        fileNumbers(i) = inf;
    end
end
[~, sortedIndices] = sort(fileNumbers);
imageFiles = imageFiles(sortedIndices);

% 打开总质心结果文件
centroidAllFileName = fullfile(outputFolder, '质心结果.txt');
fid = fopen(centroidAllFileName, 'w');
fprintf(fid, '所有图像质心提取结果（格式：图片编号 目标编号 X Y）\n');

% 打开累计位移量结果文件
cumulativeDriftFileName = fullfile(outputFolder, '累计位移量.txt');
fidDrift = fopen(cumulativeDriftFileName, 'w');
fprintf(fidDrift, '所有图像累计位移量结果（格式：图片编号 cumulative_dx cumulative_dy）\n');
% 写入第一帧累计漂移量（0, 0）
fprintf(fidDrift, '%d %.2f %.2f\n', 1, 0.0, 0.0);

%% 遍历处理每张图片
fprintf('开始图片处理...\n');

% 初始化前一帧图像变量
prevImgGray = [];

% 初始化累计漂移量（相对于初始时刻）
cumulativeDrift = [0, 0];

for i = 1:length(imageFiles)
    imgPath = fullfile(inputFolder, imageFiles(i).name);
    img = imread(imgPath);
    % 如果输入不是灰度图则转换为灰度图像
    if size(img, 3) == 3
        imgGray = rgb2gray(img);
    else
        imgGray = img;
    end

    % TopHat变换
    topHatImg = imtophat(imgGray, se);

    % 自适应阈值分割
    h = fspecial('gaussian', [winSize winSize], winSize/6);
    localMean = imfilter(double(topHatImg), h, 'replicate');
    localMeanSq = imfilter(double(topHatImg).^2, h, 'replicate');
    localStd = sqrt(localMeanSq - localMean.^2);
    thresholdImg = localMean + m * localStd;
    bwImg = double(topHatImg) > thresholdImg;

    % 虚警抑制
    bwClean = bwareaopen(bwImg, minArea);
    stats = regionprops(bwClean, 'Area');
    areas = [stats.Area];
    labeledImg = bwconncomp(bwClean);
    L = labelmatrix(labeledImg);
    bwClean = ismember(L, find(areas >= minArea & areas <= maxArea));

    % 目标定位
    stats = regionprops(bwClean, imgGray, 'Centroid', 'BoundingBox', 'Area', 'MeanIntensity', 'Image');

    % 限制最终目标个数并处理近距离目标
    if length(stats) > maxTargets
        scores = [stats.MeanIntensity];
        [~, idx] = sort(scores, 'descend');
        keepIdx = [];
        for iTarget = 1:length(idx)
            currentIdx = idx(iTarget);
            currentCentroid = stats(currentIdx).Centroid;
            if isempty(keepIdx)
                keepIdx = [keepIdx, currentIdx];
            else
                distances = pdist2(currentCentroid, vertcat(stats(keepIdx).Centroid));
                if all(distances >= minDistance)
                    keepIdx = [keepIdx, currentIdx];
                end
            end
            if length(keepIdx) >= maxTargets
                break;
            end
        end
        stats = stats(keepIdx);
    else
        if length(stats) > 1
            scores = [stats.MeanIntensity];
            [~, idx] = sort(scores, 'descend');
            keepIdx = [];
            for iTarget = 1:length(idx)
                currentIdx = idx(iTarget);
                currentCentroid = stats(currentIdx).Centroid;
                if isempty(keepIdx)
                    keepIdx = [keepIdx, currentIdx];
                else
                    distances = pdist2(currentCentroid, vertcat(stats(keepIdx).Centroid));
                    if all(distances >= minDistance)
                        keepIdx = [keepIdx, currentIdx];
                    end
                end
            end
            stats = stats(keepIdx);
        end
    end

    % 质心提取实现
    centroidResults = []; % 存储质心结果
    resultImg = imgGray;

    for k = 1:length(stats)
        % 粗定位质心
        bbox = stats(k).BoundingBox;
        cx_min = bbox(1);
        cy_min = bbox(2);
        cx_max = bbox(1)+bbox(3);
        cy_max = bbox(2)+bbox(4);
        cx_coarse = floor(0.5*(cx_max + cx_min));
        cy_coarse = floor(0.5*(cy_max + cy_min));

        % 加权质心法精确定位
        % 确保窗口不超出图像范围
        startX = max(1, cx_coarse - windowRadius);
        endX = min(size(imgGray,2), cx_coarse + windowRadius);
        startY = max(1, cy_coarse - windowRadius);
        endY = min(size(imgGray,1), cy_coarse + windowRadius);

        % 提取窗口内图像
        windowImg = imgGray(startY:endY, startX:endX);
        [rows, cols] = size(windowImg);

        % 计算加权质心
        sumWeights = 0;
        sumX = 0;
        sumY = 0;
        for y = 1:rows
            for x = 1:cols
                intensity = double(windowImg(y,x));
                weight = intensity^2; % 使用灰度值平方作为权重
                sumWeights = sumWeights + weight;
                sumX = sumX + weight * (startX + x - 1);
                sumY = sumY + weight * (startY + y - 1);
            end
        end
        if sumWeights > 0
            cx_precise = sumX / sumWeights;
            cy_precise = sumY / sumWeights;
        else
            cx_precise = cx_coarse;
            cy_precise = cy_coarse;
        end

        % 记录质心结果
        centroidResults = [centroidResults; cx_precise, cy_precise];
    end

    % 初始化运动向量
    motionVec = [0, 0];

    % 如果不是第一帧，进行背景运动估计（相位相关法）
    if i > 1
        % 图像预处理（降噪）
        img1 = wiener2(double(prevImgGray), [5 5]);
        img2 = wiener2(double(imgGray), [5 5]);
    
        % 相位相关法估计帧间位移
        [H, W] = size(img1);
        win = hann(H) * hann(W)';
        F1 = fft2(img1 .* win);
        F2 = fft2(img2 .* win);
        R = F1 .* conj(F2);
        R = R ./ (abs(R) + 1e-8);
        r = ifft2(R);
        r = fftshift(r);
        [~, maxIdx] = max(r(:));
        [ypeak, xpeak] = ind2sub(size(r), maxIdx);
        cy = floor(H/2) + 1;
        cx = floor(W/2) + 1;
        dy = ypeak - cy;
        dx = xpeak - cx;
        
        % 设置位移阈值
        if abs(dx) > W/4 || abs(dy) > H/4
            dx = 0;
            dy = 0;
        end
        
        % 使用相位相关结果作为全局运动向量
        motionVec = [dx, -dy];
        
        % 更新累计漂移量
        cumulativeDrift = cumulativeDrift + motionVec;
    end

    % 写入质心结果到总文件
    for k = 1:size(centroidResults, 1)
        fprintf(fid, '%d %d %.2f %.2f\n', i, k, centroidResults(k,1), centroidResults(k,2));
    end

    % 写入累计位移量到文件
    if i > 1
        fprintf(fidDrift, '%d %.2f %.2f\n', i, cumulativeDrift(1), cumulativeDrift(2));
    end

    % 保存当前帧作为下一帧的参考
    prevImgGray = imgGray;
end
fclose(fid);% 关闭文件
fclose(fidDrift);% 关闭累计漂移量文件
fprintf('所有图片处理完成！结果已保存到指定文件夹。\n');