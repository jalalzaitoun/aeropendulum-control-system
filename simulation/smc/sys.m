function xdot=sys(t,x)

%sys
M=0.36;
J=0.0106;
D=0.03;
G=9.81;
C=0.0076;
Km=0.0296;
Xr=1;
U=Xr;

xdot=zeros(2,1);
xdot(1)=x(2);
xdot(2)=((Km*U)-(C*x(2))-(M*G*D*sin(x(1))))/J;
end
