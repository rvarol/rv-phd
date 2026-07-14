clear all; clc;

syms x y z la mu real

% Objective function
f = x^2 + y^2 + z^2;

% Constraint functions
g = x + y + 2*z; % equals 2
h = x^2 + y^2 - z; % equals 0

% Compute the partial derivatives
fx = diff(f,x); fy = diff(f,y); fz = diff(f,z);
gx = diff(g,x); gy = diff(g,y); gz = diff(g,z);
hx = diff(h,x); hy = diff(h,y); hz = diff(h,z);

% Solve the Lagrange multiplier expression
[L,M,X,Y,Z] = solve(fx-la*gx-mu*hx, ...
                    fy-la*gy-mu*hy, ...
                    fz-la*gz-mu*hz, ...
                    g-2, ...
                    h );

% Display the solutions
disp('Solutions for X:'); disp(X);
disp('Solutions for Y:'); disp(Y);
disp('Solutions for Z:'); disp(Z);

res1 = eval(subs(f,{x,y,z},{X(1),Y(1),Z(1)}));
res2 = eval(subs(f,{x,y,z},{X(2),Y(2),Z(2)}));

% Evaluate the solution
disp('Minimum solution:'); disp(min(res1,res2));
disp('Maximum solution:'); disp(max(res1,res2));