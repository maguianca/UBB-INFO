f=@(x) 0.5*(sin(4*x-1)-sin(x+2)+1)+cos(x)./2-0.5;
clf;hold on;grid on; %axis square;
axis([-0.501 0.751 -0.501 0.751]);
set(gca,'fontsize',25);
xticks([-0.5:0.25:0.75]);yticks([-0.5:0.25:0.75]);
text(-0.05,-0.05,'0','fontsize',12);
set(gca,'xaxislocation','origin');
set(gca,'yaxislocation','origin');
fplot(f,[-0.5,0.75],'-b','linewidth',4);
legend("off");
n=0;
x0=-0.5;x1=0.75;
text(x0-0.04,0.03,['x_' num2str(n)],'fontsize',28,'fontweight','bold');
n=n+1;
plot(x0,f(x0),'ok','Markerfacecolor','k','markersize',8);
plot([x0 x0],[0 f(x0)],'k--','Linewidth',2.5);
plot(x0,0,'or','Markerfacecolor','r','markersize',9.5);
text(x1+0.02,0.03,['x_' num2str(n)],'fontsize',28,'fontweight','bold');
plot(x1,f(x1),'ok','Markerfacecolor','k','markersize',8);
plot([x1 x1],[0 f(x1)],'k--','Linewidth',2.5);
plot(x1,0,'or','Markerfacecolor','r','markersize',9.5);
n=n+1;
waitforbuttonpress;
while true
x2=x0-(x0-x1)/(f(x0)-f(x1))*f(x0);
plot([x0 x1],[f(x0) f(x1)],'r-','LineWidth',1.5);
if f(x0)*f(x1)>0
plot([x1 x2],[f(x1) 0],'r-','LineWidth',1.5);
end
axis([-0.501 0.751 -0.501 0.751]);
waitforbuttonpress;
plot(x2,f(x2),'ok','Markerfacecolor','k','markersize',8);
text(x2+0.03/n,0.03,['x_' num2str(n)],'fontsize',28,'fontweight','bold','color','k');
plot([x2 x2],[0 f(x2)],'k--','Linewidth',2.5);
plot(x2,0,'or','Markerfacecolor','r','markersize',9.5);
n=n+1;
if n==6
title("Secant method");
break;
end
x0=x1;
x1=x2;
waitforbuttonpress;
end
