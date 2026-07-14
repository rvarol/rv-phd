function depth = phase2depth_trans(phase, wavelength, normalized_speed_of_light)
    k_free = 2 * pi / wavelength;
    k_medium = normalized_speed_of_light * k_free;
    
    depth  = phase * (k_free * k_medium / (k_free - k_medium));
end