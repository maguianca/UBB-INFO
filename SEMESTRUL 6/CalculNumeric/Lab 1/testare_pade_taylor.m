pkg load symbolic
syms x
f=sqrt(1+x^2)
taylor(f, x)
taylor(f,x,'expansionpoint',0,'order',5)
pade_sym(f,1,2)
g=x*cos(2*x)
taylor(g,x)
#pade_sym(g,1,2)
#taylorCoef(f,x,4)# imi da coeficientu doar de la x^4

