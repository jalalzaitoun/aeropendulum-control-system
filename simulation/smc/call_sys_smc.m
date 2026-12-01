clc 
clear all 
close all 

global U_record T_record idx
U_record = [];
T_record = [];
idx = 1;


t=0:0.1:20;
x0=[0,0];
[t,x]=ode45('sys_SMC',t,x0);

figure(1)
subplot(2,1,1);
plot(t,x(:,1),'-b','linewidth',2)
xlabel('Time(sec)'),ylabel('Amplitude')
title('x موضع الزاوية ');


subplot(2,1,2);
plot(t,x(:,2),'-k','linewidth',2)
xlabel('Time(sec)'),ylabel('Amplitude')
title('x^{.}السرعة الزاوية ')
% قص البيانات لتناسب الطول الفعلي
U_plot = U_record(1:idx-1);
T_plot = T_record(1:idx-1);

figure(2)
plot(T_plot, U_plot, '-r', 'LineWidth', 2)
xlabel('Time (sec)')
ylabel('Control Signal U (Volt)')
title('إشارة التحكم U(t)')
grid on