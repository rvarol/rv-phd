function [phase_pos] = get_phase_pos(means,min_peak_distance)
    [pks, loc] = findpeaks(means,'MinPeakDistance',min_peak_distance);

    phase_pos = [];
    for i = 2:size(loc,2)
        phase_pos = [phase_pos loc(i)+floor((loc(i)-loc(i-1))/2)];
    end
end

