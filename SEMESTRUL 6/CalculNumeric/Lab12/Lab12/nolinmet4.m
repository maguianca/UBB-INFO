f=@(x) 0.5*(sin(4*x-1)-sin(x+2)+1)+cos(x)./2-0.5;
df=@(x) 0.5*(4*cos(4*x-1)-cos(x+2))-sin(x)./2;
clf;hold on;grid on; %axis square;
axis([-0.501 0.751 -0.501 0.751]);
set(gca,'fontsize',12);
xticks([-0.5:0.25:0.75]);yticks([-0.5:0.25:0.75]);
text(-0.02,-0.025,'0','fontsize',12);
set(gca,'xaxislocation','origin');
set(gca,'yaxislocation','origin');
fplot(f,[-0.5,0.75],'-b','linewidth',4);
legend("off"); 
n=0;
a=-0.5;b=0.75;
x0=0.53;
text(x0-0.04,0.03,['x_' num2str(n)],'fontsize',18,'fontweight','bold');
n=n+1;
plot(x0,f(x0),'ok','Markerfacecolor','k','markersize',8);
plot([x0 x0],[0 f(x0)],'k--','Linewidth',2.5);
plot(x0,0,'or','Markerfacecolor','r','markersize',10);
waitforbuttonpress;
while true
x1=x0-f(x0)/df(x0);
fplot(@(x) f(x0)+df(x0)*(x-x0),[a,b],'r-','LineWidth',1.5);
legend("off"); 
axis([-0.501 0.751 -0.501 0.751]);
waitforbuttonpress;
plot(x1,0,'or','Markerfacecolor','r','markersize',10);
text(x1-0.04,0.03,['x_' num2str(n)],'fontsize',18,'fontweight','bold','color','k');
if n==4
title("Newton method");  
break;
end
waitforbuttonpress;
plot([x1 x1],[0 f(x1)],'k--','Linewidth',2.5);
plot(x1,f(x1),'ok','Markerfacecolor','k','markersize',8);
x0=x1;
n=n+1;
waitforbuttonpress;
end