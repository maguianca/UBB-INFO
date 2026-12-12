clc
pkg load symbolic
syms x
w=exp(-x^2)
a=-Inf
b=Inf
n=3
pi3=orto_poly_sym_type('Hermite',n)
nodes=solve(pi3,x)'
coefs=gauss_coefs_sym(w,a,b,nodes)
rest_fara_f=int(pi3^2*w,x,a,b)/factorial(2*n)
