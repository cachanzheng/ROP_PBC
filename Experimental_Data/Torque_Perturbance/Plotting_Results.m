close all
clc
clear all

%% ROP
% Load CSV file
data = readmatrix('prueba1_ROP_2nm.csv');

% Extract time and second column
time = data(:,1);
rpm = data(:,2);
va=data(:,4);

% Plot
figure;

subplot(2,1,1)
plot(time/1000, rpm, 'b-', 'LineWidth', 1.5);
ylabel('Speed (rpm)','Interpreter','latex');
title('ROP Controller','Interpreter','latex');
xlim([0 25]);
xticks(0:5:30);
grid on;

subplot(2,1,2)
plot(time/1000, va, 'b-', 'LineWidth', 1.5);
xlabel('Time (s)','Interpreter','latex');
ylabel('$v_a$ (V)','Interpreter','latex');
xlim([0 25]);
ylim([1 16])
xticks(0:5:30);
grid on;

%% PI
% Load CSV file
data = readmatrix('prueba3_PI_2nm_0_1.csv');

% Extract time and second column
time = data(:,1);
rpm = data(:,2);
va=data(:,4);

% Plot
figure;

subplot(2,1,1)
plot(time/1000, rpm, 'b-', 'LineWidth', 1.5);
ylabel('Speed (rpm)','Interpreter','latex');
title('PI Controller','Interpreter','latex');
xlim([0 25]);
xticks(0:5:30);
grid on;

subplot(2,1,2)
plot(time/1000, va, 'b-', 'LineWidth', 1.5);
xlabel('Time (s)','Interpreter','latex');
ylabel('$v_a$ (V)','Interpreter','latex');
xlim([0 25]);
ylim([-2 25])
xticks(0:5:30);
grid on;