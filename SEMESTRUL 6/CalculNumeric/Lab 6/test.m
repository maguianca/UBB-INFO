#pkg load symbolic
#syms x

#nodes=[0 1 2]
#values=[0 1 8]
#L(x)=langrange_sym(nodes,values)
#L(nodes)

#syms x
#nodes =[0 1 2]

#Pb3 aproximati sqrt(115) cu 3 zecimale exacte prin interpolare lagrange

nodes=[81 121 100 144]
values=[9 11 10 12]



L(x)=lagrange_sym(nodes,values)
double(L(115))
format long

aprox=double(L(115))
aprox_num=LagrangeBary(nodes,values,115)
exacta=sqrt(115)
eroare=abs(aprox-exacta)
f(x)=sqrt(x)

df_4(x)=diff(f,4)
syms csi  %este intre 81 si 144
Rf_115(csi)=prod(115-nodes)/factorial(sym(4))*df_4(csi)
eroare_max=double(abs(Rf_115(81))) %< 10^-3
