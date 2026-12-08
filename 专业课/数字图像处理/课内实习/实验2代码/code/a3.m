clc; 
clear; 
close all;

f = imread('3.tif');
f = im2double(f); % 将图像数据转换为双精度格式[0,1]
figure(); % 输出原始图像
imshow(f,[]); 
title('原始图像');

[M, N] = size(f); % 获取图像尺寸
F = fft2(f); % 二维傅里叶变换
figure; % 显示傅里叶变换频谱
imshow(abs(F),[]); 
title('原始频谱');

sig = 10; % 高斯滤波器的标准差
H = lpfilter('gaussian', M, N, sig); % 创建高斯低通滤波器
G = H .* F; % 频域滤波
g = real(ifft2(G)); % 傅里叶逆变换并取实部
figure;
imshow(g,[]); 
title('不使用填充的滤波结果');

PQ = paddedsize(size(f)); % 计算最优填充尺寸
Fp = fft2(f, PQ(1), PQ(2)); % 对填充后的图像进行傅里叶变换
% 创建对应尺寸的高斯滤波器
Hp = lpfilter('gaussian', PQ(1), PQ(2), 2*sig); 
figure;
imshow(fftshift(Hp),[]); 
title('高斯滤波器');

Gp = Hp .* Fp; % 填充后的频域滤波
gp = real(ifft2(Gp)); % 傅里叶逆变换
figure;
imshow(gp,[]); 
title('使用填充的滤波结果');

gpc = gp(1:size(f,1), 1:size(f,2)); % 截取原始尺寸图像
figure;
imshow(gpc,[]); 
title('截取后的滤波结果');