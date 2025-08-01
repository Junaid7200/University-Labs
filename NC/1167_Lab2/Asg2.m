f = @(x) x * exp(-x) - 0.1;
% Initial guesses (must have sign change)
a = 0;
b = 1;
% Tolerance and max iterations
tol = 1e-5;
maxIter = 100;
for i = 1:maxIter
fa = f(a);
fb = f(b);
% False position formula
c = (a*fb - b*fa) / (fb - fa);
fc = f(c);
% Print iteration info
fprintf('Iter %d: a=%.4f, b=%.4f, c=%.6f, f(c)=%.6e\n', i, a, b, c, fc)
% Check convergence
if abs(fc) < tol
fprintf('Root found at x = %.6f after %d iterations\n', c, i);
break;
end
% Update interval
if fa * fc < 0
b = c;
else
a = c;
end
end