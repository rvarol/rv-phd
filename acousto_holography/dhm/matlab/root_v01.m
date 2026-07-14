clear all;
clc;

cycle_count = 2;
num_enumarator = 1:1:99;
extension = 'tiff';

[~, s2] = size(num_enumarator);

folder = 'D:\\RV\\Projects\\116E743\Holography\\Data\\newdata\\050819_200202\\';

punc1 = '/';
punc2 = '.';

frames = [];

for i = 1:s2
    r1 = imread(sprintf('%s%s%s%s', ...
                folder, ...
                string(num_enumarator(i)), ...
                punc2, ...
                extension));

    r2 = r1(:,:,1:3);

    if size(frames,1) == 0
        frames = zeros(size(r1,1),size(r1,2),size(num_enumarator,2));
    end
        
    frames(:, :, i) = rgb2gray(r2);
end

%% Reconstruction
intensity_squared = (double(frames)).^2;

[M, N, I] = size(frames);

dc_squared = sum(intensity_squared, 3) / I;
dev_sub = repmat(dc_squared, [1 1 I]);

% Calculate the deviations cos(alpha)*(|R|Ox) + sin(alpha)*(|R|*Oy)
deviations = (intensity_squared - repmat(dc_squared, [1 1 I])) / 2;

% Then we apply Pseudo Inverse matrix technique, {which can be expressed 
% as (A*A)^-1 A*b = X, A(coefficient matrix), b(result matrix), X(unknowns matrix)}. 
% x1 and x2's are unknowns, A is Ka and Kb's, b is deviations.
alpha = cycle_count * 2.0 * pi * (0:I-1) / I;
A = [cos(alpha); sin(alpha)]';
Aplus = (A' * A) \ A';

% Calculate; a = |R|Ox , b = |R|Oy
a = sum((deviations .* repmat(permute(Aplus(1, :), [1 3 2]), [M N 1])), 3);
b = sum((deviations .* repmat(permute(Aplus(2, :), [1 3 2]), [M N 1])), 3);

% Since a^2 + b^2 = |R|^2 * |O|^2 and dc_squared = |R|^2 + |O|^2, we have 
% a second order system whose solution gives us amplitude and phase

% Calculate delta
delta = dc_squared.^2 - 4 * (a.^2 + b.^2);

% Calculate the amplitude and phase solution using the SVD method
amplitude = squeeze(sqrt((dc_squared - sqrt(delta)) / 2));
phase = squeeze(atan2(b, a));

%% Phase unwrapping
wrapped_phase = phase;

[M,N] = size(wrapped_phase);
    
% Get poisson's value.
poisson_val = wrapped_phase;

[M, N] = size(wrapped_phase);

DX = diff(wrapped_phase,1,2);
DY = diff(wrapped_phase,1,1);
WDXD = wrapToPi([zeros(1,size(wrapped_phase,2)); DY]);
WDYD = wrapToPi([zeros(size(wrapped_phase,1),1) DX]);
WDX = wrapToPi([DY; zeros(1,size(wrapped_phase,2))]);
WDY = wrapToPi([DX zeros(size(wrapped_phase,1),1)]);
poisson_val = (WDX - WDXD) + (WDY - WDYD);

% Apply discrete cosine transform.
poisson_val_dct = dct2(poisson_val);

% Create unwrapped phase coefficients. in discrete cosine domain.
phase_dct = zeros(M, N);

% Calculate unwrapped phase coefficients.
for i = 1:M
    for j = 1:N
        if ((i ~= 1) || (j ~= 1))
            phase_dct(i,j) = poisson_val_dct(i,j) / ...
                (2 * (cos(pi * (i - 1) / M) + cos(pi * (j - 1) / N) - 2));
        else
            phase_dct(i,j) = poisson_val_dct(i,j);
        end
    end
end

% Apply inverste discrete cosine transform.
unwrapped_phase = idct2(phase_dct);

%% Phase to depth transformation
wavelength = 0.437;
normalized_speed_of_light = 1.633;

k_free = 2 * pi / wavelength;
k_medium = normalized_speed_of_light * k_free;

depth  = unwrapped_phase * (k_free * k_medium / (k_free - k_medium));

%% Correction for objective aberration
X = repmat([1:M]',1,N);
rX = reshape(X',[M*N,1]);
rY = repmat([1:N]',M,1);
rZ = reshape(depth',[M*N,1]);

fitZ = fit([rX,rY],rZ,'poly22');
calZ = feval(fitZ,[rX,rY]);
zz = reshape(calZ,[N,M])';

depth = depth - zz;

%%
step_count = 1.5:0.1:2.5;

depths = zeros(1216,1920,size(step_count,2));

figure;

for i = 1:size(step_count,2)
    disp(i);
    depths(:,:,i) = analyze_machzehnder(double(frames),step_count(i),5.21,1.633);
    subplot(4,3,i); mesh(depths(:,:,i)); pause(0.1);
end