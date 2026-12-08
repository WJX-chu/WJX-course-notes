clear;
clc;
close all;

%% 直方图显示与分析
I = imread('1.tif'); % 索引图像
figure;
imshow(I); % 输出原图
title('原始图像');
L = 255; % 图像灰度级范围
bins = 64; % 指定灰度区间数量
bin_width = L / bins; % 区间宽度

%% imhist函数绘制
figure;
[matlab_counts, matlab_x] = imhist(I, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('原始图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');