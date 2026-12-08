clear;
clc;

%% 灰度调整与幂次变换
[A, map] = imread('Fig1-1.tif'); % 索引图像

X = imadjust(A, [], [], 0.5); % 对图像A进行灰度调整
figure, imshow(X); % 输出调整后的图像
imwrite(X, 'gamma=0.5.jpg'); % 输出图像
Y = imadjust(A, [], [], 1);
figure, imshow(Y);
imwrite(Y, 'gamma=1.jpg');
Z = imadjust(A, [], [], 2);
figure, imshow(Z);
imwrite(Z, 'gamma=2.jpg');