input_field = imread('../deneme.tif');
input_field = input_field(:, :, 1);
figure(1), imshow(input_field, []);

ft_input_field = fftshift(fft2(input_field));
[N, M] = size(ft_input_field);

j = sqrt(-1);
width = 256*10^-6;
height = 256*10^-6;
lambda = 632*10^-9; %632 nm
k = 2*pi/lambda; %amplitude of wavenumber
circle = zeros(N,M);
output_field = zeros(N,M);
z = 100*10^-6; %distance
L = zeros(N,M);


for n=1:N
    for m=1:M
        kx = 2*pi*(n-N/2-1)/width;
        ky = 2*pi*(m-M/2-1)/height;
        if ((kx^2 + ky^2) < k^2)
            circle(n,m) = 1; % bu satýr sadece circle'ý kontrol için eklendi
            L(n,m) = exp(j*z*sqrt((k^2)-kx^2-ky^2));
            output_field(n,m) = ft_input_field(n,m)*L(n,m);
        else
            circle(n,m) = 0;
        end
    end
end

% figure(2), imshow(c, []);

output_field = ifft2(output_field);
figure(2), imshow(abs(output_field), []);