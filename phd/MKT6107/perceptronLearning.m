clear all; clc;
% inputs
X = [1 1 -1 -1; 1 1 1 -1]';

% outputs
Y = [0 1];

% bias
b = 0.5;

% bias + initial weights
w = [b 0.5 -1 -0.5]';

% train the perceptron
iteration_count = 0
for i = 1:100
    for j = 1 : size(X,2)
        % compute the predicted output
        a = hardlim(w' * X(:,j));
        
        disp("Predicted: " + a + ", Expected: " + Y(j));
        
        % if the expected output is positive and result is negative
        if Y(j) == 1 && a <= 0
            w = w +  X(:,j);
        end
        
        % if the expected output is negative and result is positive
        if Y(j) == 0 && a > 0
            w = w - X(:,j);
        end
        
        % display information about the bias and weights
        disp("Iteration " + i + " | " + " Bias: " + w(1) + ...
             " | Weights: " + w(2) + ", " + w(3) + ", " + w(4));
         iteration_count = iteration_count + 1;
    end
    
    e = norm(Y - hardlim(w'*X));
    if e == 0
        break;
    end
end

disp("Bias: " + w(1) + " | Weights: " + w(2) + ", " + w(3) + ", " + w(4));

% display information about the results
for input_index = 1:size(X,2)
    Y_predicted = hardlim(w' * X(:,input_index));
    disp("INPUT " + input_index + " | Expected: " + Y(input_index) + ", Predicted: " + Y_predicted);
end