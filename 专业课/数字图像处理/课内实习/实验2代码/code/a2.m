clc; 
clear; 
close all;

img = imread('2.tif'); % 获取原图
figure(); % 新建窗口
imshow(img); % 显示原图
title('原始图像'); % 图像标题

F = fft2(img); % 对原始图像进行二维快速傅里叶变换
S = abs(F); % 计算频谱的振幅谱
figure(); 
imshow(S,[]); 
title('傅里叶频谱');

Fc = fftshift(F); % 将频谱中心从左上角移至矩阵中心
figure(); 
imshow(abs(Fc),[]); 
title('中心化频谱');

S2 = log(1 + abs(Fc)); % 应用对数变换公式log(1+|Fc|)
figure(); 
imshow(S2,[]); 
title('对数变换后频谱');

F2 = ifftshift(Fc); % 将频谱中心移回左上角
figure(); 
imshow(abs(F2),[]); 
title('反中心化频谱');
% 对反中心化频谱执行二维快速傅里叶逆变换（取结果实部）
f_inverse = real(ifft2(F2)); 
figure(); 
imshow(f_inverse,[]); 
title('重构图像');