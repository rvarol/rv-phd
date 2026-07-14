clear all; clc;

%% Here we set the file names
input_folder = "G:\Data\01_AcousticVibration\Final\Unprocessed\HUVEC\";
output_folder = "G:\Data\01_AcousticVibration\Final\Output\";

input_dir = dir(input_folder);
current_index = 10;
disp(strcat("Processing: ",input_folder,input_dir(current_index).name));
%% Here we extract the frames
video_reader = VideoReader(strcat(input_folder,input_dir(current_index).name));
frames = read(video_reader);
frames = squeeze(frames(:,:,1,:));
frame_count = size(frames,3);
%%
video_width = video_reader.Width;
video_height = video_reader.Height;

%% Select first and last frames
plot(squeeze(frames(10,10,1:frame_count)));
set(gcf, 'Position', [10 650 2500 300]);
r1 = drawrectangle();

first_frame = floor(r1.Position(1));
last_frame = floor(r1.Position(1)+r1.Position(3));

close all;

%% Here we extract the sinusoidal parameters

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

y_plot = amplitude * sin(2*pi*frequency*x + phase_shift) + offset;
plot(y); hold on; plot(y_plot);

%% Reconstruct the first frame
%period_count = 2;
%ff = floor(first_frame+2*period);
%indices = ff:ff+period_count*period;
%depth = Reconstructor.Reconstruct(double(squeeze(frames(:,:,indices))),period_count);

%mesh(rescale(depth));
%xlim([0 video_width]);
%ylim([0 video_height]);

%% Reconstruct all the frames
step_count = 2;
start_indices = first_frame:20:last_frame-step_count*period;
depths = zeros(video_reader.Height,video_reader.Width,size(start_indices,2));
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

%% Calculate the total depth
[total_depth, amplitude] = Reconstructor.Reconstruct( ...
        double(squeeze(frames(:,:,first_frame:last_frame))), ...
        (last_frame-first_frame)/period);
    
mesh(total_depth);
view([0 90]);
xlim([1 256]);
ylim([1 256]);
pause(1);
%close all;

%% Save the results
save(strcat(output_folder,input_dir(current_index).name,".mat"),"depths","total_depth");


