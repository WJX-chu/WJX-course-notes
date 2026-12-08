clear;
clc;

I = imread('coins.png'); % 索引图像
J = imnoise(I, 'salt & pepper', 0.2); % 添加椒盐噪声

% 均值滤波
h = ones(5,5)/25; % 滤波器
tic;
I_ave = imfilter(J, h);
t_ave = toc;
% 中值滤波
tic;
I_med = medfilt2(J, [5,5]); % 5x5中值滤波器
t_med = toc;

imshow(I);
title('原始图像');
figure, imshow(J); 
title('添加椒盐噪声后的图像');
figure, imshow(I_ave); 
title('均值滤波后的图像');
figure, imshow(I_med); 
title('中值滤波后的图像');
fprintf('均值滤波运行时间: %.6f 秒\n', t_ave);
fprintf('中值滤波运行时间: %.6f 秒\n', t_med);

% 保存时间
fileID = fopen('均值滤波运行时间（单位：s）.txt', 'a');
fprintf(fileID, '%.6f\n', t_ave);
fclose(fileID);
fileID = fopen('中值滤波运行时间（单位：s）.txt', 'a');
fprintf(fileID, '%.6f\n', t_med);
fclose(fileID);
disp('运行时间已保存');