pkg load symbolic
#syms a real positive
#f=sqrt(a+x)
#taylor(f, x)
#taylor(f, x,'expansionpoint',0,'order',11)
#diff(f,x)
#diff(f,x,2)
#subs(diff(f,x,2),x,0)
#subs(diff(f,x,2),x,0)/factorial(2)
#edit taylorCoef.m
#c=taylorCoef(f,x,3)
#c=taylorCoef(f,x,3)
#c=taylorCoef(f,x,3)
#c=taylorCoef(f,x,3)


#syms x a
#f=sqrt(a+x)
#taylor(f,x,'expensionpoint',0,'order',11)
syms x
R=pade_sym(exp(x),3,2)

taylor(R,'order',3+2+1)
taylor(exp(x),'order',3+2+1)

f=sqrt((1+x/2)/(1+2*x))

#pade_test(f,1,1,a=0,b=3)

pade_test(exp(x),1,1,a=0-1,b=2)
