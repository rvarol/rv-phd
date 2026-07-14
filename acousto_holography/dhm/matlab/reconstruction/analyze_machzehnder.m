function [thickness,amplitude] = analyze_machzehnder(frames, cycles, wavelength, normalized_speed_of_light)
    [M, N, ~] = size(frames);
    
    % Resolve raw phase.
    [amplitude, raw_phase] = resolve(frames, cycles);
    
    % Unwrap phase.
    phase = phase_unwrap(raw_phase);
    %phase = unwrap_phase(raw_phase);
    
    % Obtain thickness.
    thickness = phase2depth_trans(phase, wavelength, normalized_speed_of_light);
    
    X = repmat([1:M]',1,N);
    rX = reshape(X',[M*N,1]);
    rY = repmat([1:N]',M,1);
    rZ = reshape(thickness',[M*N,1]);
    
    fitZ = fit([rX,rY],rZ,'poly22');
    calZ = feval(fitZ,[rX,rY]);
    zz = reshape(calZ,[N,M])';

    %mesh(thickness);
    %figure;
    %mesh(zz);

    thickness = thickness - zz;

    %figure;
    %mesh(thickness);
end
