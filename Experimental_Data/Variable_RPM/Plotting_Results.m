close all
clc
clear all

%% ROP
% Load CSV file
data = readmatrix('ROP_var_prueba1_BETA2.csv');

% Extract data
time = data(:,1)/1000;  % Convert milliseconds to seconds
rpm = data(:,2);
va = data(:,4);

% Plot
figure;

subplot(2,1,1)
plot(time, rpm, 'b-', 'LineWidth', 1.5);
ylabel('Speed (rpm)','Interpreter','latex');
title('ROP Controller','Interpreter','latex');
xlim([0 30]);
xticks(0:5:30);
grid on;

subplot(2,1,2)
plot(time, va, 'b-', 'LineWidth', 1.5);
xlabel('Time (s)','Interpreter','latex');
ylabel('$v_a$ (V)','Interpreter','latex');
xlim([0 30]);
ylim([1 16])
xticks(0:5:30);
grid on;


%% PI
% Load CSV file
data = readmatrix('PID_var_prueba2.csv');

% Extract data
time = data(:,1)/1000;  % Convert milliseconds to seconds
rpm = data(:,2);
va = data(:,5);

% Plot
figure;

subplot(2,1,1)
plot(time, rpm, 'b-', 'LineWidth', 1.5);
ylabel('Speed (rpm)','Interpreter','latex');
title('PI Controller','Interpreter','latex');
xlim([0 30]);
xticks(0:5:30);
grid on;

subplot(2,1,2)
plot(time, va, 'b-', 'LineWidth', 1.5);
xlabel('Time (s)','Interpreter','latex');
ylabel('$v_a$ (V)','Interpreter','latex');
xlim([0 30]);
ylim([-2 25])
xticks(0:5:30);
grid on;