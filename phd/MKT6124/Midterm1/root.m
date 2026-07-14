clear all; clc;

% Problem values
weights = [5,10,8,6,6,3,4];
values = [8,6,10,7,9,8,6];
max_weight = 15;

% Initialize the optimizer
gk = GeneticAlgorithm_Knapsack(weights,values,max_weight,4);

disp("Initial population:");
disp(gk.population);

% Run the training step for 100 times
for i = 1:100
    gk.Step();
    
    disp(strcat("Iteration ",string(i)," Fitness"));
    disp(gk.GetFitness());
end

disp("Final population:");
disp(gk.population);