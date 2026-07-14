% Parameters
amplitude = 22; % Amplitude of the sinusoidal wave
frequency = 2; % Frequency of the sinusoidal wave in Hz
duration = 1/frequency;  % Duration of the waveform in seconds
samplingRate = 44100; % Sampling rate (number of samples per second)

% Time vector
t = 0:1/samplingRate:duration;

% Create sinusoidal wave
waveform = amplitude * sin(2*pi*frequency*t);

area = 1e-6 * 1e-6;
force = waveform * area;

% Plot the waveform
subplot(1,2,1);
plot(t, waveform, 'LineWidth', 2);
xlabel('Time (s)');
ylabel('Pressure [Pa]');
ylim([-1.1*amplitude 1.1*amplitude]);
title('Acoustic Pressure');

subplot(1,2,2);
plot(t, force, 'LineWidth', 2);
xlabel('Time (s)');
ylabel('Force [N]');
ylim([-1.1*max(force) 1.1*max(force)]);
title('Acoustic Force');
