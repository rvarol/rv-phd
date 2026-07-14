function [ax1,ax2,lineLossContent,lineLossStyle,lineLossTotal]=initializeStyleTransferPlots()

% Initialize training progress plot.
fig1 = figure;

% Double the width and height of the figure.
fig1.Position(3:4) = 2*fig1.Position(3:4);

ax1 = subplot(2,2,1:2);

% Plot the three losses on the same axes.
hold on
lineLossTotal = animatedline('Color',[0.85 0.325 0.098]);
lineLossContent = animatedline('Color','r');
lineLossStyle = animatedline('Color','b');

% Customize appearance of the graph.
legend('Total Loss','Content Loss','Style Loss');
ylim([0 inf])
xlabel("Iteration")
ylabel("Loss")
grid on

% Initialize image plot.
ax2 = subplot(2,2,3:4);
axis off

end