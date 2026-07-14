% This script simulates mach-zehnder inteferometer. Simulation includes a
% sphere cell model. All noise values are normalized. Phase noise normalized
% to 2pi. Camera noise is scaled to camera gain. Amplitude noise is scaled
% to laser electric field amplitude.
function simulate_machzehnder(efield, efield_width, efield_height, wavelength, ...
    ref2obj_ratio, propagation_distance, cell_radius, cell_relative_permeability, ...
    cell_transmittance, cell_reflectance, amplitude_noise_rms, phase_noise_rms)
    
    % General variables.
    root2 = sqrt(2);
    [M, N] = size(efield);
    
    % Calculate peak-to-peak noise values except camera noise.
    phase_noise = (rand(M, N) - 0.5) * phase_noise_rms * root2;
    amplitude_noise = (rand(M, N) - 0.5) * amplitude_noise_rms * root2;
    
    % Calculate field scale factors.
    ref_scale = ref2obj_ratio / (ref2obj_ratio + 1);
    obj_scale = 1 / (ref2obj_ratio + 1);
    
    % Find reference field by applying propagation.
    efield_ref = propagate(efield * ref_scale, wavelength, propagation_distance);
    
    % Find transmittance object field.
    [efield_obj_trans, transmittance_obj_trans, depth_obj_trans] = ...
        model_sphere_transmittance(efield * obj_scale, efield_width, efield_height, ...
        wavelength, propagation_distance, cell_radius, cell_relative_permeability, ...
        cell_transmittance);
    
    % Find reflectance object field.
    [efield_obj_refl, reflectance_obj_refl, height_obj_refl] = ...
        model_sphere_reflectance(efield * obj_scale, efield_width, efield_height, ...
        wavelength, propagation_distance, cell_radius, cell_reflectance);
    
    % Add phase and amplitude noise.
    efield_obj_trans = efield_obj_trans .* (1 + amplitude_noise) .* exp(2i * pi * phase_noise);
    efield_obj_refl = efield_obj_refl .* (1 + amplitude_noise) .* exp(2i * pi * phase_noise);
    
    trans_itf = zeros(M, N, 8);
    refl_itf = zeros(M, N, 8);
    
    for idx = 1:8
        % Shift the reference efield.
        efield_ref2 = efield_ref * exp(pi * 0.5i * (idx - 1));
        
        % Find intensity of the interference field.
        trans_itf(:, :, idx) = intensity(interfere(efield_ref2, efield_obj_trans));
        refl_itf(:, :, idx) = intensity(interfere(efield_ref2, efield_obj_refl));
    end
    
    [amplitude_trans, phase_trans] = resolve(trans_itf, 2);
    [amplitude_refl, phase_refl] = resolve(refl_itf, 2);

    % Apply phase unwrapping.
    phase_trans = phase_unwrap(phase_trans);
    phase_refl = phase_unwrap(phase_refl);
    
    % Calculate reflectance and transmittance.
    transmittance = amplitude_trans ./ abs(efield * obj_scale);
    reflectance = amplitude_refl ./ abs(efield * obj_scale);
    thickness = phase2depth_trans(phase_trans, wavelength, 1 / cell_relative_permeability);
    height = phase2depth_refl(phase_refl, wavelength);
    
    % Plot amplitude and phase diagrams for both transmittance and reflectance interferometry.
    x_vals = (-efield_width / 2):(efield_width / M):...
        ((efield_width / 2) - (efield_width / M));
    y_vals = (-efield_height / 2):(efield_height / N):...
        ((efield_height / 2) - (efield_height / N));
    
    % Noise gain calculation.
    err2_transmittance = (transmittance_obj_trans - transmittance) .^ 2;
    err2_thickness = (depth_obj_trans - thickness) .^ 2;
    err2_reflectance = (reflectance_obj_refl - reflectance) .^ 2;
    err2_height = (height_obj_refl - height) .^ 2;
    
    std_transmittance = sqrt(sum(err2_transmittance(:)) / (M * N));
    std_thickness = sqrt(sum(err2_thickness(:)) / (M * N));
    std_reflectance = sqrt(sum(err2_reflectance(:)) / (M * N));
    std_height = sqrt(sum(err2_height(:)) / (M * N));
    
    ng_transmittance = std_transmittance / amplitude_noise_rms;
    ng_thickness = std_thickness / (wavelength * (phase_noise_rms / 2 * pi));
    ng_reflectance = std_reflectance / amplitude_noise_rms;
    ng_height = std_height / (wavelength * (phase_noise_rms / 2 * pi));
    
    figure;
    imshow(trans_itf(:, :, 1));
    colorbar;
    
    figure;
    imshow(trans_itf(:, :, 3));
    colorbar;
    
    thickness = thickness * (2 * cell_radius) / (max(max(thickness)) - min(min(thickness)));
    
    figure;
    mesh(x_vals, y_vals, thickness);
    colorbar;
end