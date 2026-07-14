function [efield_o, transmittance, depth] = model_sphere_transmittance(efield_i, efield_width, efield_height, ...
    wavelength, propagation_distance, radius, relative_permeability, norm_transmittance)
    
    % Parse size of the field.
    [M, N] = size(efield_i);
    
    % Position of the sphere center.
    x0 = efield_width / 2;
    y0 = efield_height / 2;
    
    % Calculate pixel dimensions.
    pixel_width = efield_width / M;
    pixel_height = efield_height / N;
    
    % Create thickness array
    th = zeros(M, N);
    trans = ones(M, N) * norm_transmittance;
    
    % Calculate thickness for entire field.
    for m = 1 : M
        for n = 1 : N
            th(m, n) = 2 * sqrt(cut(radius ^ 2 - ((pixel_width * (m - 1) - x0) ^ 2 + ...
                (pixel_height * (n - 1) - y0) ^ 2)));
        end
    end
    
    % Calculate transmittance matrix.
    trans = trans .^ th;
    
    % Calculate shift matrix.
    shift = exp(2i * pi * ((propagation_distance - th) / wavelength + ...
        th / (wavelength / relative_permeability)));
    
    % Calculate output field.
    efield_o = efield_i .* shift .* trans;
    
    % Depth;
    depth = th;
    
    % Transmittance;
    transmittance = trans;
end

function y = cut(x)
    if (x > 0)
        y = x;
    else
        y = 0;
    end
end