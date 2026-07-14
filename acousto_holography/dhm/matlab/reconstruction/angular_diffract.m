% Field heigth and width in micrometers.
% Wavenumber in rad/micrometers.
function field_out = angular_diffract(field_in, field_width, field_height, ...
    z, wavenumber)

    % Convert to si units.
    z_si = z * 1e-6;
    field_width_si = field_width * 1e-6;
    field_height_si = field_height * 1e-6;
    k = wavenumber * 1e6;
    
    % Apply fft.
    f_field_in = fftshift(fft2(field_in));
    
    [M, N] = size(f_field_in);
    
    f_field_out = zeros(M, N);
    
    m = 1:M;
    n = 1:N;
    
    kx = (2 * pi / field_width_si) * (m - (M/2 + 1));
    ky = ((2 * pi / field_height_si) * (n - (N/2 + 1)))';
    
    KX = repmat(kx, [N 1]);
    KY = repmat(ky, [1 M]);
    
    KXY = KX.*KX + KY.*KY;
    
    f_field_out = f_field_in .* exp(1i * z_si * sqrt(k^2 - KXY)) .* circ(sqrt(KXY) / k);
                
    field_out = ifft2(ifftshift(f_field_out));
end

function y = circ(x)
    if (x >= 1)
        y = 0;
    else
        y = x;
    end 
end