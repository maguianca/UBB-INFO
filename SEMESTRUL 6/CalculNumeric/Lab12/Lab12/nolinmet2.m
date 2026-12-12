f=@(x) 0.5*(sin(4*x-1)-sin(x+2)+1)+cos(x)./2-0.5;
n=0;
a=-0.5;b=2;
while true
clf;hold on;grid on; %axis square;
set(gca,'fontsize',25);
xticks([-0.5:0.25:2]);yticks([-0.5:0.25:0.75]);
text(-0.05,-0.05,'0','fontsize',25);
set(gca,'xaxislocation','origin');
set(gca,'yaxislocation','origin');
fplot(f,[-0.5,2],'-b','linewidth',3);
%axis([-0.501 2.001 -1.001 1.001]);
legend("off");
text(a-0.06,0.03,['a_' num2str(n)],'fontsize',25,'fontweight','bold');
plot(a,f(a),'ok','Markerfacecolor','k','markersize',10);
plot([a a],[0 f(a)],'k--','Linewidth',2.5);
text(b+0.02,0.03,['b_' num2str(n)],'fontsize',25,'fontweight','bold');
plot(b,f(b),'ok','Markerfacecolor','k','markersize',10);
plot([b b],[0 f(b)],'k--','Linewidth',2.5);
waitforbuttonpress;
plot([a b],f([a b]),'r--','linewidth',2);
c=a-(a-b)/(f(a)-f(b))*f(a);
waitforbuttonpress;
plot(c,f(c),'or','Markerfacecolor','r','markersize',10);
text(c-0.06,0.03,['c_' num2str(n)],'fontsize',25,'fontweight','bold','color','r');
plot([c c],[0 f(c)],'r--','Linewidth',2.5);
if n==3
 title("False position method");
 break
end
waitforbuttonpress;
if f(a)*f(c)<0
text(b+0.02,0.03,['b_' num2str(n)],'fontsize',25,'fontweight','bold','Color','m');
plot(b,f(b),'om','Markerfacecolor','m','markersize',10);
plot([b b],[0 f(b)],'m--','Linewidth',2.5);
plot(c,f(c),'og','Markerfacecolor','g','markersize',10);
text(c-0.06,0.03,['c_' num2str(n)],'fontsize',25,'fontweight','bold','color','g');
plot([c c],[0 f(c)],'g--','Linewidth',2.5);
  text(a-0.06,0.03,['a_' num2str(n)],'fontsize',25,'fontweight','bold','color','g');
plot(a,f(a),'og','Markerfacecolor','g','markersize',10);
plot([a a],[0 f(a)],'g--','Linewidth',2.5);
  b=c;
else
text(a-0.06,0.03,['a_' num2str(n)],'fontsize',25,'fontweight','bold','color','m');
plot(a,f(a),'om','Markerfacecolor','m','markersize',10);
plot([a a],[0 f(a)],'m--','Linewidth',2.5);
text(b+0.02,0.03,['b_' num2str(n)],'fontsize',25,'fontweight','bold','Color','g');
plot(b,f(b),'og','Markerfacecolor','g','markersize',10);
plot([b b],[0 f(b)],'g--','Linewidth',2.5);
plot(c,f(c),'og','Markerfacecolor','g','markersize',10);
text(c-0.06,0.03,['c_' num2str(n)],'fontsize',25,'fontweight','bold','color','g');
plot([c c],[0 f(c)],'g--','Linewidth',2.5);
  a=c;
end
n=n+1;
waitforbuttonpress;
end
