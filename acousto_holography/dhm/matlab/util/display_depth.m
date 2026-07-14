function display_depth(thickness,amplitude)
%DISPLAY_DEPTH Summary of this function goes here
% Detailed explanation goes here
% Show thickness.
    if size(thickness,1) ~= 0    
        figure('units','normalized','outerposition',[0 0 1 1]);
        mesh(thickness);
        colorbar;
        title('Thickness(um)');
    end
    
    if size(amplitude,1) ~= 0
        % Show image.
        figure;
        mesh(amplitude);
        colorbar;
        title('Amplitude');
    end
end

