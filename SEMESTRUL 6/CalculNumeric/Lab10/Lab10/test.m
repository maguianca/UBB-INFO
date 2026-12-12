clc
f= @(x) 4./(1+x.^2)
pkg load symbolic
syms x
%int(f(x))
R=reprectangle(f,0,1,50)
T=reptrapezium(f,0,1,50)
P=pi

##syms x a b fa fb fm
##m=(a+b)/2
##L= (x-m)*(x-b)/((a-m)*(a-b)) *fa ... %in a da 1
##  + (x-a)*(x-b)/((m-a)*(m-b)) *fm ...
##  + (x-a)*(x-m)/((b-a)*(b-m))*fb;

%L=expand(L)
%Simpson=factor(simplify(int(L,x,a,b)))

R=reprectangle(f,0,1,50)
T=reptrapezium(f,0,1,50)
S=repsimpson(f,0,1,50)
Q=adquad2(f,0,1)
T=romberg(f,0,1,4)
P=pi

##clf
##fplot(f,[0,1])
##axis([0 1 0 4])

