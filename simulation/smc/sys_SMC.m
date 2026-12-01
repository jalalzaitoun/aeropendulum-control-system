function xdot=sys_SMC(t,x)
global U_record T_record idx
if isempty(U_record)
    U_record = zeros(1e5, 1); % حجم تقريبي
    T_record = zeros(1e5, 1);
    idx = 1;
end
%sys
M=0.36;
J=0.0106;
D=0.03;
G=9.81;
C=0.0076;
Km=0.0296;
Xr=15;
%SMC 
a  = 2;       % سطح انزلاق ناعم (بطيء نسبيًا)
K  = 1.8;     % كسب خفيف
pp = 0.95;
S=(a*(Xr-x(1)))-x(2);
U=(J*((((C/J)-a)*x(2))+((M*G*D*sin(x(1)))/J)+(K*abs(S)^pp*sign(S)))/Km)
U_record(idx) = U;
T_record(idx) = t;
idx = idx + 1;
xdot=zeros(2,1);
xdot(1)=x(2);
xdot(2)=((Km*U)-(C*x(2))-(M*G*D*sin(x(1))))/J;
end
