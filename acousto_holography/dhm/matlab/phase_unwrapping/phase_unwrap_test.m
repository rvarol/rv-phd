function phase_unwrap_test(phase_map, noise_rms)
    root2 = sqrt(2);
    [M, N] = size(phase_map);
    
    % Calculate noise matrix and add it to phase map.
    Ns = (rand(M,N) - 0.5) * noise_rms / root2;
    Pn = Ns + phase_map;
    
    % Wrap phase map to [-pi,pi] space.
    Wpn = wrapToPi(Pn);
    
    figure;
    mesh(1:M, 1:N, Wpn);
    colorbar;
    
    % Get unwrapped result.
    Uwpn = phase_unwrap(Wpn);
    
    figure;
    mesh(1:M, 1:N, Uwpn);
    colorbar;
    
    % Get difference matrix and calculate the Euclidian distance.
    diff = phase_map - Uwpn;
    mean_diff = sum(diff(:)) / (M*N);
    D = (phase_map - Uwpn - mean_diff).^2;
    
    % Get RMS of the Euclidian distance.
    Drms = sqrt(sum(D(:)) / (M * N));

    % Calculate noise gain.
    Ng = Drms / noise_rms
end