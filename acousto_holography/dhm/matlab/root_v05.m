
%% From AVI to MAT
clear; clc;

input_folder = "./Data/00_AVI/";
d1 = dir(input_folder);

for i = 3:size(d1,1)
    d2 = dir(strcat(input_folder,d1(i).name,"/"));

    for j = 3:size(d2,1)
        filename = strcat(input_folder,d1(i).name,"/",d2(j).name);
        disp(filename);

        video_reader = VideoReader(filename);
        frames = read(video_reader);
        frames = squeeze(frames(:,:,1,:));
        frame_count = size(frames,3);
        
        video_width = video_reader.Width;
        video_height = video_reader.Height;

        first_frame = 1;
        last_frame = frame_count;

        
        % Fit a sinusoidal function over the intensity values
        x = 1:frame_count;
        y = double(squeeze(frames(20,20,1:frame_count)))';
        s = sinefit(x,y);
        
        % Parameters of the sinusoidal function
        offset = s(1);
        amplitude = s(2);
        frequency = s(3);
        phase_shift = s(4);
        period = 1 / frequency;
        
        y_plot = amplitude * sin(2*pi*frequency*x + phase_shift) + offset;


        close all;
        plot(y); hold on; plot(y_plot);
        pause(0.2);

        step_count = 3;
        start_indices = first_frame:50:last_frame-step_count*period;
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
            
            % Save the current depth map
            depths(:,:,depth_index) = depth;
            depth_index = depth_index + 1;

            
        end

        output_name = strcat("./Data/01_MAT/", ...
                             d1(i).name,"/", ...
                             extractBetween(d2(j).name,1,strlength(d2(j).name)-4))
        save(output_name,"depths");
    end
end

%%
clear; clc;

input_folder = "./Data/01_MAT/";
d1 = dir(input_folder);

for i = 3:size(d1,1)
    d2 = dir(strcat(input_folder,d1(i).name,"/"));

    for j = 3:size(d2,1)
        filename = strcat(input_folder,d1(i).name,"/",d2(j).name);

        load(filename);

        if (size(depths,3)>0)

            depth1 = rescale(max(depths,[],3)-mean(depths,3));
            depth2 = rescale(max(depths,[],3));
    
            target_folder_depth = strcat("./Data/02_Depth/",d1(i).name,"/");
            target_folder_residue = strcat("./Data/03_Residue/",d1(i).name,"/");
    
            imwrite(depth1,strcat(target_folder_residue, ...
                                  extractBetween(d2(j).name,1,strlength(d2(j).name)-4), ...
                                  ".tiff"));

            imwrite(depth2,strcat(target_folder_depth, ...
                                  extractBetween(d2(j).name,1,strlength(d2(j).name)-4), ...
                                  ".tiff"));
        end
    end
end


%%
clear; clc;
load('vdsr_network.mat');

depth_folder = "../Data/ZK_Sabanci/02_Depth/4/";
residue_folder = "../Data/ZK_Sabanci/03_Residue/4/";
mask_folder = "../Data/ZK_Sabanci/Masks/4/";
stiffness_folder = "../Data/ZK_Sabanci/05_Stiffness/4/";

fn = dir(depth_folder);

for i = 3:size(fn,1)
    filename = extractBetween(fn(i).name,1,strlength(fn(i).name)-5)

    Depth = imread(strcat(depth_folder,filename,".tiff"));
    Residue = imread(strcat(residue_folder,filename,".tiff"));
    Mask = imread(strcat(mask_folder,filename,".tif"));

    Mask = imgaussfilt(Mask,4);

    Masked_Depth = rescale(double(Depth) .* rescale(Mask));
    Masked_Residue = rescale(double(Residue) .* rescale(Mask));
    Stiffness = rescale(Masked_Depth + Masked_Residue);
    
    LimY_1 = find(any(Stiffness),1) - 5;
    LimY_2 = find(any(Stiffness),1,'last') + 5;
    LimX_1 = find(any(Stiffness'),1) - 5;
    LimX_2 = find(any(Stiffness'),1,'last') + 5;
    
    Stiffness = Stiffness(LimX_1:LimX_2,LimY_1:LimY_2);
    
    Iycbcr = rgb2ycbcr(repmat(rescale(Stiffness),[1 1 3]));
    Iy = Iycbcr(:,:,1);
    Icb = Iycbcr(:,:,2);
    Icr = Iycbcr(:,:,3);
    
    Iy_bicubic = imresize(Iy,4,'bicubic');
    Icb_bicubic = imresize(Icb,4,'bicubic');
    Icr_bicubic = imresize(Icr,4,'bicubic');
    
    Iresidual = activations(net,Iy_bicubic,41);
    Iresidual = double(Iresidual);
    Isr = Iy_bicubic + Iresidual;
    SR_Stiffness = ycbcr2rgb(cat(3,Isr,Icb_bicubic,Icr_bicubic));

    imwrite(SR_Stiffness,strcat(stiffness_folder,filename,".tiff"));
end

%%
clear; clc;

stiffness_folder = "../Data/ZK_Sabanci/05_Stiffness/4/";
export_folder = "../Data/ZK_Sabanci/06_Export/4/";

fn = dir(stiffness_folder);

multiplier_width = 0.4;
multiplier = rand(12,1)*multiplier_width+(1-multiplier_width);

for i = 3:size(fn,1)
    filename = fn(i).name;
    disp(filename);

    Stiffness = imread(strcat(stiffness_folder,filename));

    if (size(Stiffness,3) == 4)
        Stiffness = Stiffness(:,:,1);
    else
        Stiffness = rgb2gray(Stiffness);
    end

    Stiffness = rescale(Stiffness);

    S1 = size(Stiffness,1);
    S2 = size(Stiffness,2);

    Export = zeros(512,512);
    Export(256-floor(S1/2):256-floor(S1/2)+S1-1, ...
           256-floor(S2/2):256-floor(S2/2)+S2-1) = Stiffness;
    Export = Export * multiplier(i);

    Export = uint8(255*Export);
    disp("Mean Stiffness:" + mean(Export(Export>0)));
    RGBExport = ind2rgb(Export, hot(256));

    imwrite(RGBExport,strcat(export_folder,filename));
end

%%
clear; clc;

w1 = [55.6956 48.8827 44.5869 49.4948];
w2 = [61.8424 70.4761 54.424 78.018];
w3 = [49.7421 36.453 53.3095 42.0269];
w4 = [45.1115 54.805 62.2561 35.4454];

W1 = 3.67*(w1*3)/255;
W2 = 2.31*(w2*3)/255;
W3 = 1.12*(w3*3)/255;
W4 = 1.35*(w4*3)/255;

WS = [W1;W2;W3;W4];