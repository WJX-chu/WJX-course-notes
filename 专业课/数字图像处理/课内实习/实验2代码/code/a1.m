clc; 
clear; 
close all;

img = imread('1.tif'); % 输入原始图像
figure();
imshow(img); % 输出原始图像
title('原始图像');

%% 边缘提取
bw1 = edge(img,'roberts');
bw2 = edge(img,'Prewitt');
bw3 = edge(img,'sobel');
bw4 = edge(img,'log');

figure;
subplot(2,2,1);
imshow(bw1);
title('边缘图像：roberts算子');

subplot(2,2,2);
imshow(bw2);
title('边缘图像：Prewitt算子');

subplot(2,2,3);
imshow(bw3);
title('边缘图像：sobel算子');

subplot(2,2,4);
imshow(bw4);
title('边缘图像：log算子');

%% 空域锐化
img = imread('1.tif'); % 输入原始图像
figure();
imshow(img); % 输出原始图像
title('原始图像');

p1 = fspecial('prewitt'); %使用prewitt算子进行图像处理
edge1 = imfilter(img,p1); %图像滤波
figure(); 
imshow(edge1); 
title('滤波图像：prewitt算子');
out1 = edge1 + img; %锐化图像=滤波图像+原始图像
figure(); 
imshow(out1); 
title('锐化图像：prewitt算子');

p2 = fspecial('sobel'); %使用sobel算子进行图像处理
edge2 = imfilter(img,p2); %图像滤波
figure(); 
imshow(edge2); 
title('滤波图像：sobel算子');
out2 = edge2 + img; %锐化图像=滤波图像+原始图像
figure(); 
imshow(out2); 
title('锐化图像：sobel算子');

p3 = fspecial('laplacian',0); %使用laplacian算子进行图像处理
img3 = im2double(img); %将图像转换为双精度[0,1]
edge3 = imfilter(img3,p3,'replicate'); %图像滤波
figure(); 
imshow(edge3,[]); 
title('滤波图像：laplacian-4');
out3 = img3 - edge3; %锐化图像=原始图像-滤波图像
mmin = min(min(out3));
mmax = max(max(out3));
out3_255 = im2uint8((out3-mmin)/(mmax-mmin)); %归一化到[0,1]再转换回[0,255]
figure(); 
imshow(out3_255,[]); 
title('锐化图像：laplacian-4');

p4 = [1 1 1;1 -8 1;1 1 1]; %滤波算子
img4 = im2double(img); %将图像转换为双精度[0,1]
edge4 = imfilter(img4,p4,'replicate'); %图像滤波
figure(); 
imshow(edge4,[]); 
title('滤波图像：laplacian-8');
out4 = img4 - edge4; %锐化图像=原始图像-滤波图像
mmin = min(min(out4));
mmax = max(max(out4));
out4_255 = im2uint8((out4-mmin)/(mmax-mmin)); %归一化到[0,1]再转换回[0,255]
figure(); 
imshow(out4_255,[]); 
title('锐化图像：laplacian-8');

p5 = fspecial('log'); %使用log算子进行图像处理
img5 = im2double(img);
edge5 = imfilter(img5,p5); %图像滤波
figure(); 
imshow(edge5,[]); 
title('滤波图像：log');
out5 = img5 - edge5; %锐化图像=原始图像-滤波图像
mmin = min(min(out4));
mmax = max(max(out4));
out5_255 = im2uint8((out5-mmin)/(mmax-mmin)); %图像拉伸
figure(); 
imshow(out5_255); 
title('锐化图像：log');