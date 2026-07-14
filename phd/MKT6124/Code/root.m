LB = [0.1 0.1 0.1];   % Lower bound
UB = [0.5 0.5 0.5];  % Upper bound

V = LB(1):0.001:UB(1);

I = 30; % Birim ürün basina elde edilen kar

n = 480 * V; % Basarili veya basarisiz üretilen toplam ürün
f_0 = 0.05 * V.^2; % Baski hizindan kaynaklanan fire orani

%plot(f_1);

r = LB(2):0.001:UB(2);

C_1 = 1.2*r.^1.4;
f_2 = 5 - 0.75*r;

%plot(C_1);
%plot(f_2);

h = LB(3):0.001:UB(3);

C_2 = 1.2*h.^1.5;
f_3 = 5-0.75*h;

%plot(C_2);
%plot(f_3);

C_1 = 0;
%C_2 = 0;

f_1 = 0;
f_2 = 0;
%f_3 = 0;

p = (1-f_1) * (1-f_2) * (1-f_3);
C = n .* (C_1 + C_2);

y = n.*p.*I-C;

plot(y)

%%
ObjectiveFunction = @ObjectiveFunction;
nvars = 3;    % Number of variables
ConstraintFunction = @simple_constraint;


[x,fval] = ga(ObjectiveFunction,nvars,[],[],[],[],LB,UB, ...
    ConstraintFunction)

options = optimoptions(@ga,'MutationFcn',@mutationadaptfeasible,'FunctionTolerance',1e-15);
% Next we run the GA solver.
[x,fval] = ga(ObjectiveFunction,nvars,[],[],[],[],LB,UB, ...
    ConstraintFunction,options)

options = optimoptions(options,'PlotFcn',{@gaplotbestf,@gaplotmaxconstr}, ...
    'Display','iter');

% Next we run the GA solver.
[x,fval] = ga(ObjectiveFunction,nvars,[],[],[],[],LB,UB, ...
    ConstraintFunction,options)

X0 = [0.4 2.5 2.5]; % Start point (row vector)
options.InitialPopulationMatrix = X0;
% Next we run the GA solver.
[x,fval] = ga(ObjectiveFunction,nvars,[],[],[],[],LB,UB, ...
    ConstraintFunction,options)

