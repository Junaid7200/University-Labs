% Main Test Script
x = [1 2 3 4];  % Must be equally spaced for these specific formulas
f = @(x) x.^3 + 2*x.^2 - x + 3;
y = f(x);

% 1. Create the Table (Same as before)
Table = divided_diff(x, y);
disp('Divided Difference Table:');
disp(Table);

% 2. Evaluate using Forward Formula (Image 2)
val_fwd = newton_forward_equal(x, Table, 1.5);
fprintf('Forward Approx at x=1.5: %.4f\n', val_fwd);

% 3. Evaluate using Backward Formula (Image 4)
val_bwd = newton_backward_equal(x, Table, 3.5);
fprintf('Backward Approx at x=3.5: %.4f\n', val_bwd);


% ---------------------------------------------------------
% 1. TABLE GENERATION (Unchanged)
% ---------------------------------------------------------
function Table = divided_diff(x, y)
    n = length(x);
    Table = zeros(n, n+1);
    Table(:,1) = x(:);
    Table(:,2) = y(:);
    for col = 3 : n+1
        order = col - 2;
        for row = 1 : (n - order)
            numerator = Table(row+1, col-1) - Table(row, col-1);
            denominator = x(row+order) - x(row);
            Table(row, col) = numerator / denominator;
        end
    end
end

% ---------------------------------------------------------
% 2. FORWARD EQUAL INTERVAL EVALUATION (Based on Image 2)
% ---------------------------------------------------------
function y_val = newton_forward_equal(x, Table, u)
    % Formula: f(x0) + sh*f[...] + s(s-1)h^2*f[...] ...
    
    n = length(x);
    h = x(2) - x(1);        % Calculate step size h
    s = (u - x(1)) / h;     % Calculate s = (x - x0) / h
    
    % First term is f(x0)
    y_val = Table(1, 2);
    
    % Initialize product terms
    s_term = 1;  % Will become s, s(s-1), etc.
    h_term = 1;  % Will become h, h^2, h^3...
    
    % Loop through the TOP diagonal (Forward uses top)
    for k = 1 : n-1
        % Update s_term: s * (s-1) * (s-2)...
        s_term = s_term * (s - (k-1));
        
        % Update h_term: h * h * h...
        h_term = h_term * h;
        
        % Get Divided Difference from Top Row (Col k+2)
        diff_val = Table(1, k+2);
        
        % Add to sum
        y_val = y_val + (s_term * h_term * diff_val);
    end
end

% ---------------------------------------------------------
% 3. BACKWARD EQUAL INTERVAL EVALUATION (Based on Image 4)
% ---------------------------------------------------------
function y_val = newton_backward_equal(x, Table, u)
    % Formula: f(xn) + sh*f[...] + s(s+1)h^2*f[...] ...
    
    n = length(x);
    h = x(2) - x(1);        % Step size h
    s = (u - x(n)) / h;     % Calculate s = (x - xn) / h
    
    % First term is f(xn) (Bottom value of y column)
    y_val = Table(n, 2);
    
    % Initialize product terms
    s_term = 1;  % Will become s, s(s+1), etc.
    h_term = 1;
    
    % Loop through the BOTTOM diagonal (Backward uses bottom)
    for k = 1 : n-1
        % Update s_term: s * (s+1) * (s+2)... (Note the PLUS)
        s_term = s_term * (s + (k-1));
        
        % Update h_term
        h_term = h_term * h;
        
        % Get Divided Difference from Bottom of the current column
        % The valid data shrinks by 1 row each column.
        % Row index = n - k
        diff_val = Table(n - k, k + 2);
        
        % Add to sum
        y_val = y_val + (s_term * h_term * diff_val);
    end
end