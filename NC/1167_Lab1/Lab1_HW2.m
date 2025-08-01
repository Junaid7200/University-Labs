f = @(x) x .* exp(-x) - 0.1;
x0 = 0;
step = 1;
maxExpand = 50;
a = x0;
b = x0 + step;
found = false;
for k = 1:maxExpand
if f(a)*f(b) < 0
found = true;
break;
else
a = a - step;
b = b + step;
end
end
if ~found 
    error('No sign change found. Try another initial guess or function.');
end
tol = 1e-6;
maxIter = 100;
for i = 1:maxIter
c = (a+b)/2;
if f(a)*f(c) < 0
b = c;
else
a = c;
end
if abs(f(c)) < tol
break;
end
end
fprintf('Root approximation = %.4f\n', c);