clear;
clc;

%% 直方图显示与分析
I = imread('pout.tif'); % 索引图像
figure;
subplot(1, 2, 1);
imshow(I); % 输出原图
title('原始图像');
J = imadjust(I); % 对图像进行拉伸
subplot(1, 2, 2);
imshow(J); % 输出拉伸后的图像
title('拉伸后的图像');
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
figure;
[matlab_counts, matlab_x] = imhist(J, bins); % 获取imhist灰度计数和x坐标
bar(matlab_x, matlab_counts, 'g');
title('拉伸后图像直方图');
xlabel('灰度值区间');
ylabel('像素数量');

%% 自编程序绘制
counts = zeros(1, bins); % 初始化计数数组
[rows, cols] = size(J); % 统计各区间像素数量
for i = 1:rows
    for j = 1:cols
        gray_value = double(J(i,j)); % 转为双精度避免整数除法问题
        bin_index = floor(gray_value / bin_width) + 1; % 计算区间索引
        bin_index = min(bin_index, bins); % 确保不超过最大索引
        counts(bin_index) = counts(bin_index) + 1;
    end
end

% 绘制原始直方图
x = (0:bins-1)*bin_width + 2; % 区间中点坐标
figure;
bar(x, counts, 'b');
title('自编程序-直方图');
xlabel('灰度值区间');
ylabel('像素数量');
xticks(0:32:256);

% 绘制归一化直方图
total_pixels = rows * cols; % 像素值总数
normalized_counts = counts / total_pixels; % 不同灰度像素所占比例
figure;
bar(x, normalized_counts, 'r');
title('自编程序-归一化直方图');
xlabel('灰度值区间');
ylabel('像素比例');
xticks(0:32:256);