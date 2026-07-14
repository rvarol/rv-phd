clc;
clear all;
N = 2^9;
L = sqrt(N);
h = L/N;
n = [-N/2:1:N/2-1]';
x = n*h;
y = x;
w0 = L/20;

M = floor(N*w0/L);
lambda = 0.2*10^-3;
k0 = 2*pi/lambda;
zr = k0*w0^2/2;
z = 5*zr;

a = pi/h;
[X,Y] = meshgrid(x,y);
f = zeros(N,N);
f(N/2-M:N/2+M,N/2-M:N/2+M) = 1;

figure;
colormap(gray(256));
imagesc(x,y,f);
xlabel('x(mm)');
ylabel('y(mm)');
title('Initial Pattern: Amplitude');
view(2);

F=abs(fftshift(fft2(f)));
kx=[-a:2*a/N:a-2*a/N]';
ky=kx;
[KX,KY]=meshgrid(kx,ky);
figure; mesh(X,Y,F);
view(2);
%mylogim(x,y,F,2);
title('Fraunhofer Diffraction');
xlabel('x(mm)');
ylabel('y(mm)');