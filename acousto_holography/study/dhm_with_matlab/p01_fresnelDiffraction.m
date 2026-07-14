clc;
clear all;
N = 2^9; % Number of grid points
L = sqrt(N); % Dimension of the image in mm
h = L/N; % Space step
n = [-N/2:1:N/2-1]'; % Indices
x = n*h; % Grid points in mm
y=x;
w0 = L/10; % Width of the rectangular aperture in mm
M = floor(N*w0/L); % M dimension of rectangular aperture should be less than N/2
lambda = 0.5*10^-3; %Wavelength in mm
k0 = 2*pi/lambda; % Wavenumber
zr = k0*w0^2/2; % Rayleigh range
z = zr/100; % Propagation distance in the Fresnel region
a = pi/h; % Maximum frequency in radians/mm
[X,Y] = meshgrid(x,y); % Create a spatial 2D grid
f = zeros(N,N);
f(N/2-M:N/2+M,N/2-M:N/2+M) = 1; % Create the rectangular aperture

% Plot the initial amplitude and phase
figure;
subplot(3,2,1)
mesh(x,y,f)
xlabel('x(mm)');
ylabel('y(mm)');
title('Initial Pattern: Amplitude')
view(2)
subplot(3,2,2)
mesh(x,y,angle(f))
view(2)
title('Initial Pattern: Phase')
xlabel('x(mm)')
ylabel('y(mm)')

kx = [-a:2*a/N:a-2*a/N]'; % Create the spatial frequency arrays
ky=kx; 
[KX,KY] = meshgrid(kx,ky); % Create 2D frequency grid
KK = (KX.^2+KY.^2); 
F0 = fftshift(fft2(f)); % Fourier transform of object
F = exp(i*KK*z/(2*k0)).*F0; % Create the transfer function of propagation
f_f = ifft2(fftshift(F));
m_abs = max(abs(f_f(:)));
I = find(abs(f_f)<m_abs/22); % Eliminate regions where the amplitude is small to avoid phase errors

phi_f_f = angle(f_f);
phi_f_f(I) = 0;

% Plot the results after propagating a distance z
subplot(3,2,3);
mesh(X,Y,abs(f_f));
view(2)
title('Fresnel Diffraction: Amplitude')
xlabel('x(mm)')
ylabel('y(mm)')
subplot(3,2,4);
mesh(X,Y,phi_f_f)
view(2)
title('Fresnel Diffraction: Phase')
xlabel('x(mm)')
ylabel('y(mm)')
subplot(3,1,3);
plot(x,abs(f(N/2,:)),x,abs(f_f(N/2,:)),' r');
xlabel('x(mm)')
title('Slice of the Fresnel Diffraction: Amplitude')