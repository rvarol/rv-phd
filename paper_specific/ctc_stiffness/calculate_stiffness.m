function mat = calculate_stiffness(filename)
    video_reader = VideoReader(filename);
    frames = read(video_reader);
    frames = squeeze(frames(:,:,1,:));

    frame_count = size(frames,3);
    first_frame = 1;
    last_frame = frame_count;

    % Fit a sinusoidal function over the intensity values
    x = first_frame:last_frame;
    y = double(squeeze(frames(20,20,first_frame:last_frame)))';
    s = sinefit(x,y);

    % Parameters of the sinusoidal function
    offset = s(1);
    amplitude = s(2);
    frequency = s(3);
    phase_shift = s(4);
    period = 1 / frequency;
    
    start_indices = first_frame:frame_count:last_frame;
    depths = zeros(video_reader.Height,video_reader.Width,size(start_indices,2));

    depth_index = 1;
    for start_index = start_indices
        % Print current reconstruction info
        disp(strcat("Reconstructing the ", ...
             string(depth_index), ...
             "th frame. ", ...
             string(start_index), ...
             " | ", ...
             string(start_index+period)));

        % Reconstruct the current depth map
        [depth, amplitude] = Reconstructor.Reconstruct( ...
            double(squeeze(frames(:,:,start_index:10:last_frame))), last_frame/period);



        mesh(depth)
        pause(0.2);

        %mesh(depth);
        %saveas(gcf,strcat(output_path,"Depth3D_",string(depth_index),".tiff"));
        %close all;
        %imwrite(rescale(depth),strcat(output_path,"Depth_",string(depth_index),".tiff"));

        % Save the current depth map
        depths(:,:,depth_index) = depth;
        depth_index = depth_index + 1;
        mat = depth;
    end
end