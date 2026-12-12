function R=reprectangle(f,a,b,n)
  h=(b-a)/n;%lungimea unui subinterval
  m= (a+h/2) : h : (b-h/2);%lista mijloacelor
  f(m) %inaltimile dreptunghiurilor
  R=h*sum(f(m)) %suma inaltimilor
