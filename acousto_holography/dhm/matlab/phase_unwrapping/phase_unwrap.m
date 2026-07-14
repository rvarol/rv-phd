function unwrapped_phase = phase_unwrap(wrapped_phase)
    [M,N] = size(wrapped_phase);
    
    % Get poisson's value.
    poisson_val = calculate_poisson(wrapped_phase);
    
    % Apply discrete cosine transform.
    poisson_val_dct = dct2(poisson_val);
    % Create unwrapped phase coefficients. in discrete cosine domain.
    phase_dct = zeros(M, N);
    %phase_dct2 = zeros(M, N);
    
    %I = repmat(0:1:M-1,[N,1]);
    %J = repmat([0:1:N-1]',[1,M]);
    
    %denmat = 2 * cos(pi*I/M) + cos(pi*J/N) - 2;
    %phase_dct2 = poisson_val_dct ./ denmat;
    %phase_dct2(1,1) = poisson_val_dct(1,1);
    
    
    %toc
    
    % Calculate unwrapped phase coefficients.
    tic
    for i = 1:M
        for j = 1:N
            if ((i ~= 1) || (j ~= 1))
                phase_dct(i,j) = poisson_val_dct(i,j) / ...
                    (2 * (cos(pi * (i - 1) / M) + cos(pi * (j - 1) / N) - 2));
            else
                phase_dct(i,j) = poisson_val_dct(i,j);
            end
        end
    end
    toc
    
    % Apply inverste discrete cosine transform.
    unwrapped_phase = idct2(phase_dct);
end

function P = calculate_poisson(A)
    % Assign given matrix to poisson's for the sake of simplicity of
    % creating a matrix in the same size.
    P = A;
    
    [M, N] = size(A);
    
    DX = diff(A,1,2);
    DY = diff(A,1,1);
    WDXD = wrapToPi([zeros(1,size(A,2)); DY]);
    WDYD = wrapToPi([zeros(size(A,1),1) DX]);
    WDX = wrapToPi([DY; zeros(1,size(A,2))]);
    WDY = wrapToPi([DX zeros(size(A,1),1)]);
    P = (WDX - WDXD) + (WDY - WDYD);
end