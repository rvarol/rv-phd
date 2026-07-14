classdef HologramSimulator
   
    methods(Static)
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
        
        function [trans_itf, thickness] = SimulateMachZehnderInterferometry( ...
                efield, ...
                efield_width, ...
                efield_height, ...
                wavelength, ...
                ref2obj_ratio, ...
                propagation_distance, ...
                cell_radius, ...
                cell_relative_permeability, ...
                cell_transmittance, ...
                cell_reflectance, ...
                amplitude_noise_rms, ...
                phase_noise_rms, ...
                phase_difference )
            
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

            thickness = thickness * (2 * cell_radius) / (max(max(thickness)) - min(min(thickness)));


        end
        
        function [trans_itf, thickness] = SimulateMachZehnderInterferometry_CustomPhases( ...
                efield, ...
                efield_width, ...
                efield_height, ...
                wavelength, ...
                ref2obj_ratio, ...
                propagation_distance, ...
                cell_radius, ...
                cell_relative_permeability, ...
                cell_transmittance, ...
                cell_reflectance, ...
                amplitude_noise_rms, ...
                phase_noise_rms, ...
                phases )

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
            efield_ref = HologramSimulator.Propagate(efield * ref_scale, wavelength, propagation_distance);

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

            for idx = 1:size(phases,2)
                % Shift the reference efield.
                efield_ref2 = efield_ref * exp(pi * phases(idx)*1i);

                % Find intensity of the interference field.
                trans_itf(:, :, idx) = intensity(interfere(efield_ref2, efield_obj_trans));
                refl_itf(:, :, idx) = intensity(interfere(efield_ref2, efield_obj_refl));
            end

            [amplitude_trans, phase_trans] = Reconstructor.Resolve(trans_itf, 2);
            [amplitude_refl, phase_refl] = Reconstructor.Resolve(refl_itf, 2);

            % Apply phase unwrapping.
            phase_trans = Reconstructor.PhaseUnwrap(phase_trans);
            phase_refl = Reconstructor.PhaseUnwrap(phase_refl);

            % Calculate reflectance and transmittance.
            transmittance = amplitude_trans ./ abs(efield * obj_scale);
            reflectance = amplitude_refl ./ abs(efield * obj_scale);
            thickness = Reconstructor.Phase2Depth_Transmittance(phase_trans, wavelength, 1 / cell_relative_permeability);
            height = Reconstructor.Phase2Depth_Reflectance(phase_refl, wavelength);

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

            thickness = thickness * (2 * cell_radius) / (max(max(thickness)) - min(min(thickness)));


        end
        
        function efield_r = Propagate(efield_i, wavelength, displacement)
            shift = exp(2i * pi * displacement / wavelength);
            efield_r = efield_i .* shift;
        end
        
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
                    hght(m, n) = sqrt(HologramSimulator.cut(radius ^ 2 - ((pixel_width * (m - 1) - x0) ^ 2 + ...
                        (pixel_height * (n - 1) - y0) ^ 2)));
                    refl(m, n) = HologramSimulator.cut2(hght(m, n)) * surface_reflectance;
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
                    th(m, n) = 2 * sqrt(HologramSimulator.cut(radius ^ 2 - ((pixel_width * (m - 1) - x0) ^ 2 + ...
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
        
        function efield_r = interfere(efield_a, efield_b)
            efield_r = efield_a + efield_b;
        end
        
        function ifield_r = intensity(efield_i)
            ifield_r = abs(efield_i);
        end
    end
end