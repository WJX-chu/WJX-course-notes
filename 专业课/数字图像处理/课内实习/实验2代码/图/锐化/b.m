clear;
clc;
close all;

L = 255; % 图像灰度级范围
bins = 64; % 指定灰度区间数量

%% 原始图像
A = imread('1.tif'); % 索引图像
figure;
[matlab_counts, matlab_x] = imhist(A, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('原始图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');

%% log算子锐化图像
A = imread('log算子锐化图像.jpg'); % 索引图像
figure;
[matlab_counts, matlab_x] = imhist(A, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('log算子锐化图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');

%% lp4算子锐化图像
A = imread('lp4算子锐化图像.jpg'); % 索引图像
figure;
[matlab_counts, matlab_x] = imhist(A, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('lp4算子锐化图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');

%% lp8算子锐化图像
A = imread('lp8算子锐化图像.jpg'); % 索引图像
figure;
[matlab_counts, matlab_x] = imhist(A, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('lp8算子锐化图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');

%% prewitt算子锐化图像
A = imread('prewitt算子锐化图像.jpg'); % 索引图像
figure;
[matlab_counts, matlab_x] = imhist(A, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('prewitt算子锐化图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');

%% sobel算子锐化图像
A = imread('sobel算子锐化图像.jpg'); % 索引图像
figure;
[matlab_counts, matlab_x] = imhist(A, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('sobel算子锐化图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');