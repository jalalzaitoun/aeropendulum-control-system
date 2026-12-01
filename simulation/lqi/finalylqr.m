
clc;                                            
clear all;
close all;
sim = 10;
% النظام الأصلي
A = [0 1; -9.9 -0.7];
B = [0; 2.7];
C = [1 0];
D = [0];
% إضافة تكامل الخطأ
Ai = [A, zeros(2, 1); -C, 0]; % مصفوفة الحالة مع التكامل
Bi = [B; 0]; % مصفوفة الإدخال مع التكامل
Ci = [C, 0]; % مصفوفة الإخراج مع التكامل
% التحقق من قابلية التحكم للنظام الأصلي
disp('التحقق من قابلية التحكم للنظام الأصلي:');
C_original = ctrb(A, B); % مصفوفة التحكم للنظام الأصلي
rank_original = rank(C_original);
disp(['رتبة مصفوفة التحكم للنظام الأصلي: ', num2str(rank_original)]);
% التحقق من قابلية التحكم للنظام مع التكامل
disp('التحقق من قابلية التحكم للنظام مع التكامل:');
C_integral = ctrb(Ai, Bi); % مصفوفة التحكم للنظام مع التكامل
rank_integral = rank(C_integral);
disp(['رتبة مصفوفة التحكم للنظام مع التكامل: ', num2str(rank_integral)]);
% تصميم LQR
Q = [200 0 0; 0 10 0; 0 0 2000]; % State cost matrix
R = 0.1; % Control cost matrix
% حساب مصفوفة الكسب LQR
[K, S, P] = lqr(Ai, Bi, Q, R)
% النظام المغلق
Acl = Ai - Bi * K;
disp('القيم الذاتية للنظام المغلق:');
eig(Acl)
% محاكاة النظام
Br = [0; 0; 1];
Bcl = Bi + Br;
Gcl = ss(Acl, Bcl, Ci, D);
% استجابة الشرط الابتدائي
tsim = 0:0.1:sim;
u = zeros(size(tsim));
x0 = [0, 0, 0];
y = lsim(Gcl, u, tsim, x0);
figure(2);
subplot(2, 1, 1);
plot(tsim, y, 'k', 'linewidth', 2);
xlabel('time [s]');
ylabel('Amplitude');
title('Initial Condition with Integral Action');
% استجابة الخطوة الواحدة (زاوية 90 درجة مرغوبة)
r = (pi/2) * ones(size(tsim)); % إشارة مرجعية (زاوية 90 درجة أو pi/2 راديان)
y = lsim(Gcl, r, tsim, x0);
% تحويل الزاوية من راديان إلى درجة للرسم
y_deg = rad2deg(y);
subplot(2, 1, 2);
plot(tsim, y_deg, 'k', 'linewidth', 2);
xlabel('time [s]');
ylabel('Amplitude (degrees)');
title('Unit Step Response with Integral Action (90 degrees)');
pause(1);
