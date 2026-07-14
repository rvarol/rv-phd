%Initialize the particle filter and specify the default state transition function,
%the measurement likelihood function, and the resampling policy.
pf = stateEstimatorPF;
pf.StateEstimationMethod = 'mean';
pf.ResamplingMethod = 'systematic';

%Sample 1000 particles with an initial position of [0 0] and unit covariance.
initialize(pf,1000,[0 0],eye(2));

%Prior to estimation, define a sine wave path for the dot to follow. 
%Create an array to store the predicted and estimated position. Define the amplitude of noise.
t = 0:0.1:4*pi;
dot = [t; sin(t)]';
robotPred = zeros(length(t),2);
robotCorrected = zeros(length(t),2);
noise = 0.1;

%Begin the loop for predicting and correcting the estimated position based on measurements.
for i = 1:length(t)
    % Predict next position. Resample particles if necessary.
    [robotPred(i,:),robotCov] = predict(pf);
    % Generate dot measurement with random noise. This is
    % equivalent to the observation step.
    measurement(i,:) = dot(i,:) + noise*(rand([1 2])-noise/2);
    % Correct position based on the given measurement to get best estimation.
    % Actual dot position is not used. Store corrected position in data array.
    [robotCorrected(i,:),robotCov] = correct(pf,measurement(i,:));
end

%Plot the actual path versus the estimated position. Actual results may vary due to the randomness of particle distributions.

plot(dot(:,1),dot(:,2),robotCorrected(:,1),robotCorrected(:,2),'or')
xlim([0 t(end)])
ylim([-1 1])
legend('Actual position','Estimated position')
grid on
