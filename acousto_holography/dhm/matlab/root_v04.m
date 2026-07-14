d1 = dir('Input');

for i = 3:size(d1,1)
    d2 = dir(strcat("Input\",d1(i).name));

    for j = 3:size(d2,1)
        filename = strcat("Input\",d1(i).name,"\",d2(j).name);
        disp("Filename: ");
        disp(filename);
        outputname = strcat("Output\",d1(i).name,"\",extractBetween(d2(j).name,1,strlength(d2(j).name)-4),".mat");

        video_reader = VideoReader(filename);
        frames = read(video_reader);
        frames = squeeze(frames(:,:,1,:));

        frame_count = size(frames,3);
        %plot(squeeze(frames(100,100,1:frame_count)));
        
        first_frame = 1;
        last_frame = size(frames,3);
        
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

        step_count = 1;
        start_indices = first_frame:period:last_frame-step_count*period;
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
            
            
            
            %mesh(depth)
            %pause(0.2);
            
            %mesh(depth);
            %saveas(gcf,strcat(output_path,"Depth3D_",string(depth_index),".tiff"));
            %close all;
            %imwrite(rescale(depth),strcat(output_path,"Depth_",string(depth_index),".tiff"));
            
            % Save the current depth map
            depths(:,:,depth_index) = depth;
            depth_index = depth_index + 1;
        end

        save(outputname,"depths");
    end
end

%%

for i = 3:size(d1,1)
    mkdir(strcat("Output\",d1(i).name));
end

%%
FileName = strcat("E:\optic_experiments_zeynep\4-sabanci-experiments-ok\a549-cavitation-07.04.22\Movie-432-Movie Export-01.avi");

video_reader = VideoReader(FileName);
frames = read(video_reader);
frames = squeeze(frames(:,:,1,:));

%%
frame_count = size(frames,3);
%plot(squeeze(frames(100,100,1:frame_count)));

first_frame = 1;
last_frame = size(frames,3);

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

%% Reconstruct all the frames
step_count = (last_frame-first_frame) / period;
[depth, amplitude] = Reconstructor.Reconstruct( ...
        double(squeeze(frames(:,:,first_frame:last_frame))),step_count);
%%
step_count = 1;
start_indices = first_frame:period:last_frame-step_count*period;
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

%%
depth = max(depths,[],3); %-mean(depths,3);
SegmentedDepth = depth;

mesh(SegmentedDepth);
view([0 90]);


daspect([1 1 1]);

%%
r1 = drawrectangle();
disp(r1);
x1 = floor(r1.Position(1));
x2 = floor(r1.Position(1))+floor(r1.Position(3));
y1 = floor(r1.Position(2));
y2 = floor(r1.Position(2))+floor(r1.Position(4));
CroppedDepth = SegmentedDepth(y1:y2,x1:x2);
daspect([1 1 1]);

%%
