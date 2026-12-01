clc 
clear all 
close all 

t=0:0.1:15;
x0=[0,0];
[t,x]=ode45('sys',t,x0);

figure(1)
subplot(2,1,1);
plot(t,x(:,1),'-b','linewidth',2)
xlabel('Time(sec)'),ylabel('Amplitude')
title('x')

subplot(2,1,2);
plot(t,x(:,2),'-k','linewidth',2)
xlabel('Time(sec)'),ylabel('Amplitude')
title('x^{.}')
