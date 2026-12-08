clc; 
clear; 
close all;

f = imread('4.tif'); % 获取原图
figure;
imshow(f); 
title('原始图像');

F1 = fft2(f); % 对原图进行二维傅里叶变换
figure;
imshow(log(1+abs(fftshift(F1))),[]);
title('傅立叶频谱图像');

PQ = paddedsize(size(f)); % 计算最优填充尺寸
[U, V] = dftuv(PQ(1), PQ(2)); % 生成频域网格坐标U和V
D0_values = [0.01, 0.03, 0.05, 0.09]; 
for i=1:length(D0_values) % 使用for循环连续测试不同D0值
    D0 = D0_values(i) * PQ(1);
    F = fft2(f, PQ(1), PQ(2)); % 对填充后的图像进行傅里叶变换
    figure;
    imshow(log(1+abs(fftshift(F))),[]);
    title(['填充后的傅立叶频谱(D0=',num2str(D0_values(i)),')']);
    H = exp(-(U.^2 + V.^2)/(2*(D0^2))); % 计算高斯低通滤波器的传递函数
    figure;
    imshow(fftshift(H),[]); % 显示中心平移后的滤波器图像
    title(['高斯低通滤波器(D0=',num2str(D0_values(i)),')']);
    g = dftfilt(f, H); % 对原始图像使用低通滤波器进行处理
    figure;
    imshow(g,[]);
    title(['高斯低通处理后图像(D0=',num2str(D0_values(i)),')']);
    H = hpfilter('gaussian', PQ(1), PQ(2), D0); % 创建高斯高通滤波器
    g = dftfilt(f, H); % 对原始图像使用高通滤波器进行处理
    figure;
    imshow(g,[]);
    title(['高斯高通滤波后的图像(D0=',num2str(D0_values(i)),')']);
end