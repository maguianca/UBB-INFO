clc
A=randi(10,5)
tril(A) #triangle lower si upper
triu(A)
b= triu(A)*ones(5,1)
bkwsubs(A,b)


b= tril(A)*ones(5,1)
fwdsubs(A,b)

b=A*ones(5,1)
x=GaussElimPivot(A,b)

[L,U,P]=lup(A)
P*A
L*U

sol_sys_lup(A,b)

A=A'*A # A' transpusa
x=randi(5,5,1)-3
x'*A*x

R=Cholesky(A)
R'*R
A
x=sol_sys_chol(A,b)
A*x
b
