% Table Making 
function Table = divided_diff(x, y)
    n = length(x);
    Table = zeros(n, n+1); % make a table with 0 at each index

    Table(:,1) = x(:); % First column will be values of x

    Table(:,2) = y(:); % Second column will be values of y i.e. f(x)

    for col = 3 : n+1  % computing divided difference here
        order = col - 2; % computing orders for columns (1st,2nd)      
        for row = 1 : (n - order) 
            numerator = Table(row+1, col-1) - Table(row, col-1);
            denominator = x(row+order) - x(row);
            Table(row, col) = numerator / denominator;
        end
    end
end

% Evaluation function
function y0 = newton_eval(x, Table, u)
    n = length(x);

    % coefficients from first row: f(x1),f(x1,x2), f(x1,x2,x3) ...
    coeff = Table(1, 2 : n+1);

    y0 = coeff(1);      % start with f(x1)
    term = 1;           

    % build the formula automatically for remaining terms
    for k = 2:n
        term = term * (u - x(k-1)); % running product (u - x1)(u - x2)...
        y0 = y0 + coeff(k) * term;  % running equation f(x1)+(u - x1)f(x1,x2)+......
    end
end

% Test Run
x = [1 2 4 5]; 
f = @(x) x.^3 + 2*x.^2 - x + 3;
y = f(x);

Table = divided_diff(x, y)
value = newton_eval(x, Table, 3)