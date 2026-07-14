input_folder = "G:\Data\11_IzmirWoundModel\1\";
output_folder = "G:\Data\11_IzmirWoundModel\Output\1\";

input_dir = dir(input_folder);

current_index = 0;

for i = 3:size(input_dir,1)
    current_index = i;
    disp(strcat("Processing: ",input_folder,input_dir(current_index).name));
    output_file = strcat(output_folder,input_dir(current_index).name);

    video_reader = VideoReader(strcat(input_folder,input_dir(current_index).name));
    frames = read(video_reader);
    frames = squeeze(frames(:,:,1,:));
    frame_count = size(frames,3);

    video_width = video_reader.Width;
    video_height = video_reader.Height;

    intensity_vector = squeeze(frames(10,10,1:frame_count));

    save(strcat(output_file,".mat"),"frames","intensity_vector","output_file");
end
%%
clear; clc;

output_file = "";
output_folder = "G:\Data\Data\Vibration\All\";
output_dir = dir(output_folder);

for i = 3:size(output_dir,1)
    load(strcat(output_folder,output_dir(i).name));
    disp(strcat("Processing: ",output_file));
    
    plot(intensity_vector);
    set(gcf, 'Position', [10 650 2500 300]);
    r1 = drawrectangle();

    first_frame = floor(r1.Position(1));
    last_frame = floor(r1.Position(1)+r1.Position(3));
    
    close all;
    save(strcat(output_file,".mat"),"first_frame","last_frame","-append");
end
%%
clear; clc;
output_folder = "G:\Data\Data\Vibration\All\";
output_dir = dir(output_folder);

for i = 3:size(output_dir,1)
    load(strcat(output_folder,output_dir(i).name));
    disp(strcat("Processing: ",output_file));

    % Fit a sinusoidal function over the intensity values
    x = 1:size(frames,3);
    y = double(intensity_vector)';
    s = sinefit(x,y);

    % Parameters of the sinusoidal function
    offset = s(1);
    amplitude = s(2);
    frequency = s(3);
    phase_shift = s(4);
    period = 1 / frequency;
    
    step_count = 2;
    start_indices = first_frame:20:last_frame-step_count*period;
    depths = zeros(size(frames,1),size(frames,2),size(start_indices,2));
    index_count = size(start_indices,2);

    depth_index = 1;
    for start_index = start_indices
        % Print current reconstruction info
        disp(strcat("Reconstructing the ", ...
             string(depth_index), ...
             "th frame of ", ...
             string(index_count), ...
             ". ", ...
             string(start_index), ...
             " | ", ...
             string(start_index+period)));

        % Reconstruct the current depth map
        [depth, amplitude] = Reconstructor.Reconstruct( ...
            double(squeeze(frames(:,:,floor(start_index):floor(start_index+step_count*period)))), ...
            step_count);



        mesh(depth)
        pause(0.2);

        %mesh(depth);
        %saveas(gcf,strcat(output_path,"Depth3D_",string(depth_index),".tiff"));
        %close all;
        %imwrite(rescale(depth),strcat(output_path,"Depth_",string(depth_index),".tiff"));

        % Save the current depth map
        depths(:,:,depth_index) = depth;
        depth_index = depth_index + 1;
    end
    close all;
    
    % Calculate the total depth
    [total_depth, amplitude] = Reconstructor.Reconstruct( ...
            double(squeeze(frames(:,:,first_frame:last_frame))), ...
            (last_frame-first_frame)/period);

    mesh(total_depth);
    pause(1);
    close all;

    % Save the results
    save(strcat(output_file,"_Export.mat"),"depths","total_depth");
end