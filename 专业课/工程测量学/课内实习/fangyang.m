% 清空工作区和命令窗口
clear; clc; close all;

% 设置保存路径
save_path = 'F:\我的大学\自己的东西\大三下\工程测量学\';

% 定义数据
point_names = {'W1', 'W2', 'W3','ww1', 'ww2', 'ww3', 'ww4', 'ww5', ...
               'ww6', 'ww7', 'ww8', 'ww9', 'ww10', 'ww11'};

% 放样坐标（北X，东Y）
% 注意：这里北坐标对应X轴（纵轴），东坐标对应Y轴（横轴）
survey_X = [-10.504 ,-5.004 ,-6.995 ,-6.093, -5.434, -4.994, ...
            -4.772, -4.776, -5.008, -5.460, -6.144, -7.048, -8.176, -9.530];  % 北坐标 (m)
survey_Y = [65.994 ,10.005 ,-50.001 ,-40.034, -30.072, -20.076, ...
            -10.070, -0.071, 9.928, 19.919, 29.881, 39.844, 49.775, 59.695];   % 东坐标 (m)

% 根据表格数据：ΔX/cm 和 ΔY/cm
delta_X_cm = [0.4 ,0.4 ,-0.5 ,-0.7 ,0.4 ,0.9 ,0.7 ,0.5 ,0.7 ,0.3 ,0.7 ,0.6 ,0.4 ,0.6];  % ΔX/cm
delta_Y_cm = [0.6 ,-0.5 ,0.1 ,-0.7 ,0.8 ,0.2 ,-0.7 ,-0.6 ,-0.8 ,-0.9 ,0.5 ,0.1 ,0.6 ,-0.6];  % ΔY/cm

% 平面偏差 (cm)
plane_deviation = sqrt(delta_X_cm.^2 + delta_Y_cm.^2);

% ==================== 图1：点位置图（只展示放样点，不连接） ====================
figure('Position', [50, 50, 1000, 600]);

% 横轴为Y（东坐标），纵轴为X（北坐标）- 只显示离散点，不连线
plot(survey_Y, survey_X, 'bo', 'MarkerSize', 5, ...
     'MarkerFaceColor', 'b', 'MarkerEdgeColor', 'k', 'LineStyle', 'none');
hold on;

% 标注点号
for i = 1:length(point_names)
    text(survey_Y(i), survey_X(i), ['  ', point_names{i}], ...
         'FontSize', 10, 'HorizontalAlignment', 'center', ...
         'VerticalAlignment', 'top', 'FontWeight', 'bold');
end

xlabel('Y(m)', 'FontSize', 14, 'FontWeight', 'bold');
ylabel('X(m)', 'FontSize', 14, 'FontWeight', 'bold');
grid on;
axis equal;
legend('放样点', '起点(W1)', '终点(ww11)', 'Location', 'best');
hold off;

% 保存图1
saveas(gcf, [save_path, '图1_放样点点位图.png']);
fprintf('图1已保存至：%s图1_放样点点位图.png\n', save_path);

% ==================== 图2：偏差对比图（坐标形式：ΔX/cm, ΔY/cm） ====================
figure('Position', [50, 50, 1000, 600]);

% 绘制偏差点，横轴为ΔY/cm，纵轴为ΔX/cm
plot(delta_Y_cm, delta_X_cm, 'ro', 'LineWidth', 0.5, 'MarkerSize', 5, ...
     'MarkerFaceColor', 'r', 'MarkerEdgeColor', 'k');
hold on;

% 标注点号
for i = 1:length(point_names)
    text(delta_Y_cm(i), delta_X_cm(i), ['  ', point_names{i}], ...
         'FontSize', 8, 'HorizontalAlignment', 'center', ...
         'VerticalAlignment', 'top', 'FontWeight', 'bold');
end

xlabel('ΔY/cm', 'FontSize', 14, 'FontWeight', 'bold');
ylabel('ΔX/cm', 'FontSize', 14, 'FontWeight', 'bold');
grid on;
axis equal;
xlim([-1, 1]);
ylim([-1, 1]);
legend('各点偏差', 'Location', 'best');
hold off;

% 保存图2
saveas(gcf, [save_path, '图2_偏差对比图.png']);
fprintf('图2已保存至：%s图2_偏差对比图.png\n', save_path);

% ==================== 图3：平面偏差折线图 ====================
figure('Position', [50, 50, 1000, 600]);

% 绘制折线图
plot(1:length(point_names), plane_deviation, 'ro', 'LineWidth', 0.5, ...
     'MarkerSize', 5, 'MarkerFaceColor', 'b', 'MarkerEdgeColor', 'k');
hold on;

% 标注具体数值
for i = 1:length(plane_deviation)
    text(i, plane_deviation(i) + 0.05, sprintf('%.2f', plane_deviation(i)), ...
         'HorizontalAlignment', 'center', 'FontSize', 8, 'FontWeight', 'bold');
end

% 设置X轴标签
set(gca, 'XTick', 1:length(point_names));
set(gca, 'XTickLabel', point_names);
xtickangle(45);

xlabel('点名', 'FontSize', 14, 'FontWeight', 'bold');
ylabel('平面偏差(cm)', 'FontSize', 14, 'FontWeight', 'bold');
grid on;
ylim([0, max(plane_deviation) + 0.3]);
legend('平面偏差', 'Location', 'best');
hold off;

% 保存图3
saveas(gcf, [save_path, '图3_平面偏差折线图.png']);
fprintf('图3已保存至：%s图3_平面偏差折线图.png\n', save_path);

% ==================== 输出统计信息 ====================
fprintf('\n========== 偏差统计信息 ==========\n');
fprintf('点名\t\tΔX(cm)\t\tΔY(cm)\t\t平面偏差(cm)\n');
fprintf('----------------------------------------------\n');
for i = 1:length(point_names)
    fprintf('%s\t\t%.2f\t\t%.2f\t\t%.2f\n', ...
            point_names{i}, delta_X_cm(i), delta_Y_cm(i), plane_deviation(i));
end
fprintf('----------------------------------------------\n');
fprintf('平均偏差:\t%.2f\t\t%.2f\t\t%.2f\n', ...
        mean(delta_X_cm), mean(delta_Y_cm), mean(plane_deviation));
fprintf('最大偏差:\t%.2f\t\t%.2f\t\t%.2f\n', ...
        max(delta_X_cm), max(delta_Y_cm), max(plane_deviation));
fprintf('最小偏差:\t%.2f\t\t%.2f\t\t%.2f\n', ...
        min(delta_X_cm), min(delta_Y_cm), min(plane_deviation));
fprintf('==============================================\n');

fprintf('\n所有图片已保存完成！\n');