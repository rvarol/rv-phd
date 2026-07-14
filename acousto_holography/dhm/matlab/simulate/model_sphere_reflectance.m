function [efield_o, reflectance, height] = model_sphere_reflectance(efield_i, efield_width, efield_height, ...
    wavelength, propagation_distance, radius, surface_reflectance)
    
    % Parse size of the field.
    [M, N] = size(efield_i);
    
    % Position of the sphere center.
    x0 = efield_width / 2;
    y0 = efield_height / 2;
    
    % Calculate pixel dimensions.
    pixel_width = efield_width / M;
    pixel_height = efield_height / N;
    
    % Create height array
    hght = zeros(M, N);
    refl = zeros(M, N);
    
    % Calculate height and reflectance for entire field.
    for m = 1 : M
        for n = 1 : N
            hght(m, n) = sqrt(cut(radius ^ 2 - ((pixel_width * (m - 1) - x0) ^ 2 + ...
                (pixel_height * (n - 1) - y0) ^ 2)));
            refl(m, n) = cut2(hght(m, n)) * surface_reflectance;
        end
    end
    
    % Calculate shift matrix.
    shift = exp(2i * pi * ((propagation_distance - 2 * hght) / wavelength));
    
    % Calculate output field.
    efield_o = efield_i .* shift .* refl;
    
    % Height;
    height = hght;
    
    % Reflectance;
    reflectance = refl;
end

function y = cut(x)
    if (x > 0)
        y = x;
    else
        y = 0;
    end
end

function y = cut2(x)
    if (x > 0)
        y = 1;
    else
        y = 0;
    end
end