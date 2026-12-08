clear;
clc;

%% 图像反转变换
[A, map] = imread('Fig2-1.tif'); % 索引图像
L = 255; % 图像最大灰度级255
X = L - 1 - A; % 反转变换公式s = L - 1 - r

% 显示原图与反转结果
figure, imshow(A);
title('原始图像');
figure, imshow(X);
title('反转变换后的图像');

% 保存结果为JPG格式
imwrite(X, 'Fig2-1反转变换.jpg');