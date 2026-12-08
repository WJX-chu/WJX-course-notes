clear;
clc;

%% 直方图均衡化
I = imread('tire.tif'); % 索引图像
J = histeq(I, 256);
imshow(I); % 输出原图
title('原始图像');
imwrite(I, '原始图像.jpg');
figure, imhist(I, 64); % 输出原图直方图
title('原始图像直方图');

figure, imshow(J); % 输出均衡化后的图像
title('均衡化后的图像');
figure, imhist(J, 64); % 输出均衡化后图像的直方图
title('均衡化后图像的直方图');
imwrite(J, '均衡化后的图像.jpg');