classdef GeneticAlgorithm_Knapsack < handle
    properties
        weights = [];
        population = [];
        values = [];
        population_count = 0;
        max_weight = 0;
        mutation_rate = 0.4;
        bit_count = 0;
    end
    
    methods
        function obj = GeneticAlgorithm_Knapsack(weights,values,max_weight,population_count)
            obj.weights = weights;
            obj.values = values;
            obj.max_weight = max_weight;
            obj.population_count = population_count;
            obj.bit_count = size(weights,2);
            
            obj.population = logical(zeros(population_count,size(weights,2)));
            obj.Initialize();
        end
        
        % Initialize with a random population
        function Initialize(obj)
            for i = 1:obj.population_count
                for j = 1:obj.bit_count
                    obj.population(i,j) = logical(rand()<0.3);
                end
            end
        end
        
        % Calculate current fitness of the population
        function fitness = GetFitness(obj)
            fitness = zeros(1,obj.population_count);
            
            for i = 1:obj.population_count
                total_weight = sum(obj.weights.*obj.population(i,:));
                if total_weight < obj.max_weight
                    fitness(i) = sum(obj.values .* obj.population(i,:));
                else
                    fitness(i) = 0;
                end
            end
        end
        
        % Apply crossover to the best performing samples
        function Crossover(obj)
            fitness = obj.GetFitness();
            
            [ii,ii] = sort(fitness); out = fitness(ii([2,end-1]));
            fitness_limit = out(2);
            if fitness_limit == 0
                fitness_limit = max(fitness);
            end
            max_fitness_idx = (fitness >= fitness_limit);
            
            % Set the parents
            parent_count = sum(max_fitness_idx);
            parents = zeros(parent_count,obj.bit_count);
            
            % Retain the highest performing samples
            counter = 1;
            for i = 1:obj.population_count
                if max_fitness_idx(i) == 1
                    parents(counter,:) = obj.population(i,:);
                    counter = counter+1;
                end
            end
            
            % Set the children
            child_count = size(fitness,2)-parent_count;
            children = zeros(child_count,obj.bit_count);
            
            crossover_point = floor(size(obj.weights,2)/2);
            crossover_rate = 0.8;
            
            counter = 1;
            for i = 1:size(children,1)
                first_parent = counter;
                second_parent = first_parent+1;
                if second_parent > size(parents,1)
                    second_parent = 1;
                end
                
                children(i,1:crossover_point) = parents(first_parent,1:crossover_point);
                children(i,crossover_point:size(children,2)) = parents(second_parent,crossover_point:size(obj.population,2));
                
                counter=counter+1;
                if counter > size(parents,1)
                    counter = 1;
                end
            end
        end
        
        % Randomly mutate the population
        function Mutate(obj)
            for i = 1:size(obj.population,1)
                for j = 1:size(obj.population,2)
                    rand_num = rand();
                    
                    if rand_num < obj.mutation_rate
                        obj.population(i,j) = ~obj.population(i,j);
                    end
                end
            end
        end
        
        % Run a training step
        function Step(obj)
            obj.Crossover();
            obj.Mutate();
        end
    end
end