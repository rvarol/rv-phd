function efield_r = propagate(efield_i, wavelength, displacement)
    shift = exp(2i * pi * displacement / wavelength);
    efield_r = efield_i .* shift;
end