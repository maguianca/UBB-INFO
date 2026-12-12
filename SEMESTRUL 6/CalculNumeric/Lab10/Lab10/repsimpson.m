function S= repsimpson(f,a,b,n)
  h=(b-a)/n;
  m=(a+h/2):h:(b-h/2);
  x=a:h:(b-h);
  S=h/6*sum(f(x)+f(x+h)+4*f(m));
