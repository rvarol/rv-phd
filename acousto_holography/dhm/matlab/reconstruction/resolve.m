% Frames should be frames which are taken for changing reference
% beam phase multiples of two pi. Format for this is frames(x,y,n)
% n denoting frame number.
% R(reference wave), O(object wave).
function [amplitude, phase] = resolve(frames, cycle_count)
    intensity_squared = (double(frames)).^2;
    
    % Get size of the frames matrix.
    [M, N, I] = size(frames);

    % |R|^2 + |O|^2. 
    dc_squared = sum(intensity_squared, 3) / I;
    
    dev_sub = repmat(dc_squared, [1 1 I]);
    
    % Calculate the deviations cos(alpha)*(|R|Ox) + sin(alpha)*(|R|*Oy)
    deviations = (intensity_squared - repmat(dc_squared, [1 1 I])) / 2;
    
    % Name |R|Ox as a, |R|Oy as b, cos(alpha) = Ka, sin(alpha) = Kb
    % then it can be converted to system of linear equations. And name
    % deviations as D.
    % Ka * a + Kb * b = D.
    % If all them are column vectors, Ka(i) * a + Kb(i) * b = D(i). Ka
    % denoting cos(alpha(i)), Kb sin(alpha(i)). alpha(i) is equal to 
    % 2 * pi * (i - 1) / I.

    % Then we apply Pseudo Inverse matrix technique, {which can be expressed 
    % as (A*A)^-1 A*b = X, A(coefficient matrix), b(result matrix), X(unknowns matrix)}. 
    % x1 and x2's are unknowns, A is Ka and Kb's, b is deviations.
    alpha = cycle_count * 2.0 * pi * (0:I-1) / I;
    A = [cos(alpha); sin(alpha)]';
    Aplus = (A' * A) \ A';
    
    a = sum((deviations .* repmat(permute(Aplus(1, :), [1 3 2]), [M N 1])), 3);
    b = sum((deviations .* repmat(permute(Aplus(2, :), [1 3 2]), [M N 1])), 3);

    % Since a = |R|Ox and b = |R|Oy, a^2 + b^2 = |R|^2 * |O|^2. And dc_squared
    % is |R|^2 + |O|^2. Then this creates second order equation system. By using these, 
    % object and reference wave amplitude can be calculated.

    % Calculate delta(which ought to be positive).
    delta = dc_squared.^2 - 4 * (a.^2 + b.^2);

    % Find solutions. Accept the one with lower intensity as object wave.
    amplitude = squeeze(sqrt((dc_squared - sqrt(delta)) / 2));
    phase = squeeze(atan2(b, a));
end