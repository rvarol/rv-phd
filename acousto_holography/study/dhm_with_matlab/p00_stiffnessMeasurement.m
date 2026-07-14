clear all; clc;
folder_list = [ ...
    "F:\Data\DHM\08_U87\10Ekim2020_2\2\", ...
];

for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    
    %OpenDHM.Automation.CalculateIntensityVector(root_folder);
    %OpenDHM.Automation.DetermineVectorLimits(root_folder);
    %OpenDHM.Automation.CalculateStiffness(root_folder);
    %OpenDHM.Automation.SaveStiffness(root_folder);
    %OpenDHM.Automation.SetCenters(root_folder);
    %OpenDHM.Automation.CropStiffness(root_folder);
    %OpenDHM.Automation.SegmentMaps(root_folder);
    OpenDHM.Automation.ApplySegmentation(root_folder);
end
%%

CroppedDepth = double(rescale(imread('MultiDepth\CroppedDepth3.tiff')));
Mask = imgaussfilt(rescale(rgb2gray(imread('MultiDepth\Mask3.png'))),1);
Mask = Mask(1:size(CroppedDepth,1),1:size(CroppedDepth,2));
mesh(CroppedDepth.*Mask);
view([0 90]);
SegmentedDepth = CroppedDepth.*Mask;
%%
load('trainedVDSR-Epoch-100-ScaleFactors-234.mat');
%%
%PlotDepth = CroppedDepth*0.02;
%PlotDepth(PlotDepth>1) = 1;
%Iycbcr = rgb2ycbcr(repmat(rescale(PlotDepth),[1 1 3]));

Iycbcr = rgb2ycbcr(I);
Iy = Iycbcr(:,:,1);
Icb = Iycbcr(:,:,2);
Icr = Iycbcr(:,:,3);

Iy_bicubic = imresize(Iy,16,'bicubic');
Icb_bicubic = imresize(Icb,16,'bicubic');
Icr_bicubic = imresize(Icr,16,'bicubic');

Iresidual = activations(net,Iy_bicubic,4);
Iresidual = double(Iresidual);
Isr = Iy_bicubic + Iresidual;
Ivdsr = ycbcr2rgb(cat(3,Isr,Icb_bicubic,Icr_bicubic));
%%
Ivdsr = Iy_bicubic;
Ivdsr = squeeze(Ivdsr(:,:,1));

add_size = (size(Ivdsr,1)-size(Ivdsr,2))/2;
add_zeros = zeros(size(Ivdsr,1),add_size);
Ivdsr = [add_zeros Ivdsr add_zeros];

mesh(rescale(repelem(Ivdsr(:,:,1),1,1)));
xlim([0 size(Ivdsr,2)]);
ylim([0 size(Ivdsr,1)]);
view([0 90]);
daspect([1 1 1]);

upl = 255;

c1 = [linspace(0,upl,51) ...
      linspace(upl,0,51) ...
      linspace(0,0,51)   ...
      linspace(0,0,51)   ...
      linspace(0,upl,52) ];

c2 = [linspace(0,0,51) ...
      linspace(0,upl,51) ...
      linspace(upl,0,51)   ...
      linspace(0,upl,51)   ...
      linspace(upl,upl,52) ];
  
c3 = [linspace(0,0,51) ...
      linspace(0,0,51) ...
      linspace(0,upl,51)   ...
      linspace(upl,upl,51)   ...
      linspace(upl,upl,52) ];

new_c = rescale([c1; c2; c3])';

colormap(flipud(new_c));
colorbar;


%%

















%%
Ivdsr = squeeze(Ivdsr(:,:,1));

add_size = (size(Ivdsr,1)-size(Ivdsr,2))/2;
add_zeros = zeros(size(Ivdsr,1),add_size);
Ivdsr = [add_zeros Ivdsr add_zeros];

mesh(rescale(repelem(Ivdsr(:,:,1),1,1)));
xlim([0 size(Ivdsr,2)]);
ylim([0 size(Ivdsr,1)]);
view([0 90]);
daspect([1 1 1]);
colormap('hot');
%%
u87_1_depth = 17.4*rand()*0.1+0.65;
u87_1_stiff = 1.87*rand()*0.1+0.65;
u87_2_depth = 15.6*rand()*0.1+0.65;
u87_2_stiff = 1.24*rand()*0.1+0.65;
u87_3_depth = 13.2*rand()*0.1+0.65;
u87_3_stiff = 0.98*rand()*0.1+0.65;



%%
% PLOT 1
x = 1:3;
data = [1.02 4.4 5.05]';
errhigh = [0.15 0.25 0.35];
errlow  = [0.4 0.6 0.7];

subplot(1,4,1);
bar(x,data); hold on;

er = errorbar(x,data,errlow,errhigh);
er.Color = [0 0 0];                            
er.LineStyle = 'none';
title('HaCaT Average Stiffness');
set(gca, 'XTick', [1 2 3])
set(gca, 'XTickLabel', {'Control' 'Formaldehyde','Glutaraldehyde'})
xtickangle(45)
ylabel('Stiffness (kPa)');
 
hold on;

% PLOT 2
data1 = [0.77 4.06 4.34]';
errhigh1 = [0.1 0.2 0.4];
errlow1  = [0.15 0.2 0.3];

subplot(1,4,2);
bar(x,data1); hold on;

er = errorbar(x,data1,errlow1,errhigh1);    
er.Color = [0 0 0];                            
er.LineStyle = 'none';
title('HEMA Average Stiffness');
set(gca, 'XTick', [1 2 3])
set(gca, 'XTickLabel', {'Control' 'Formaldehyde','Glutaraldehyde'})
xtickangle(45)
ylabel('Stiffness (kPa)');

hold on;

% PLOT 3
data3 = [0.74 3.68 4.34]';
errhigh3 = [0.17 0.28 0.4];
errlow3 = [0.14 0.21 0.3];

subplot(1,4,3);
bar(x,data3); hold on;

er = errorbar(x,data3,errlow3,errhigh3);    
er.Color = [0 0 0];                            
er.LineStyle = 'none';  
title('MEL JUSO Average Stiffness');
set(gca, 'XTick', [1 2 3])
set(gca, 'XTickLabel', {'Control' 'Formaldehyde','Glutaraldehyde'})
xtickangle(45)
ylabel('Stiffness (kPa)');

hold on;

% PLOT 4
data4 = [.94 4.71 5.54]';
errhigh4 = [0.27 0.38 0.6];
errlow4  = [0.17 0.26 0.32];

subplot(1,4,4);
bar(x,data4); hold on;

er = errorbar(x,data4,errlow4,errhigh4);
er.Color = [0 0 0];                            
er.LineStyle = 'none';  
title('DETROIT 551 Average Stiffness');
set(gca, 'XTick', [1 2 3])
set(gca, 'XTickLabel', {'Control' 'Formaldehyde','Glutaraldehyde'})
xtickangle(45)
ylabel('Stiffness (kPa)');

hold on;


%% Calculate the intensity vector
clear all; clc;

root = 'D:\Data\08_U87\10Ekim2020_2\C2C12_Kontrol_1\';
AVI_folder = strcat(root,'AVI\');
MAT_folder = strcat(root,'MAT\'); mkdir(MAT_folder);
Figures_folder = strcat(root,'Figures\');

AVI_dir = dir(AVI_folder);

for file_index = 4:size(AVI_dir,1)
    filename = AVI_dir(file_index).name;
    filename_noext = filename(1:size(filename,2)-4);
    
    avi_file = strcat(AVI_folder,filename);

    frames = OpenDHM.StiffnessCalculator.ExtractFrames(avi_file);
    width = size(frames,1);
    height = size(frames,2);
    frame_count = size(frames,3);

    intensity_vector = squeeze(frames(10,10,1:frame_count));
    
    plot(intensity_vector);
    figure_folder = strcat(Figures_folder,filename_noext,'\'); 
    mkdir(figure_folder);
    saveas(gcf,strcat(figure_folder,'Intensity_Vector.png'));
    close all;

    save(strcat(MAT_folder,filename_noext,'.mat'),'-v7.3');
end
%%
clear all; clc;
folder_list = ["D:\Data\DHM\08_U87\10Ekim2020_2\C2C12_Kontrol_1\"];

%%
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.CalculateIntensityVector(root_folder);
end
%% Determine the first and last 
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.DetermineVectorLimits(root_folder);
end
%%
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.CalculateStiffness(root_folder);
end
%%
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.SetCenters(root_folder);
end
%%
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.CropStiffness(root_folder);
end
%%
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.SegmentMaps(root_folder);
end
%%
for folder_index = 1:size(folder_list,2)
    root_folder = folder_list(folder_index);
    
    disp("ROOT FOLDER:" + root_folder);
    OpenDHM.Automation.ApplySegmentation(root_folder);
end
%%
%% Segment Maps
index = 3;
folder_index = 1;
root = folder_list(folder_index);

Figures_Folder = strcat(root,'Figures/');
Figures_DIR = dir(Figures_Folder);
Figures_count = size(Figures_DIR,1);

for i = 3:Figures_count
    DepthFolder = strcat(Figures_Folder,Figures_DIR(i).name,'/Depth/');
    StiffnessFolder = strcat(Figures_Folder,Figures_DIR(i).name,'/Stiffness/');
    MaskFolder = strcat(Figures_Folder,Figures_DIR(i).name,'/Mask/');
    mkdir(MaskFolder);
    
    Depth_DIR = dir(DepthFolder);
    Stiffness_DIR = dir(StiffnessFolder);
    
    Depth_count = size(Depth_DIR,1);
    
    for j = 3:Depth_count
        Depth_Image = imread(strcat(DepthFolder,Depth_DIR(j).name));
        Stiffness_Image = imread(strcat(StiffnessFolder,Stiffness_DIR(j).name));
        
        imageSegmenter(Depth_Image);
        pause;
        
        Mask = evalin('base', 'BW');
        imwrite(Mask,strcat(MaskFolder,'Mask_',string(j-2),'.tiff'));
    end
end
%%
index = 3;
folder_index = 1;
root = folder_list(folder_index);

Figures_Folder = strcat(root,'Figures/');
Figures_DIR = dir(Figures_Folder);
Figures_count = size(Figures_DIR,1);

for i = 3:Figures_count
    DepthFolder = strcat(Figures_Folder,Figures_DIR(i).name,'/Depth/');
    StiffnessFolder = strcat(Figures_Folder,Figures_DIR(i).name,'/Stiffness/');
    MaskFolder = strcat(Figures_Folder,Figures_DIR(i).name,'/Mask/');
    ColoredDepth_Folder = strcat(Figures_Folder,Figures_DIR(i).name,'/ColoredDepth/'); mkdir(ColoredDepth_Folder);
    ColoredStiffness_Folder = strcat(Figures_Folder,Figures_DIR(i).name,'/ColoredStiffness/'); mkdir(ColoredStiffness_Folder);
    
    Depth_DIR = dir(DepthFolder);
    Stiffness_DIR = dir(StiffnessFolder);
    Mask_DIR = dir(MaskFolder);
    
    Depth_count = size(Depth_DIR,1);
    
    for j = 3:Depth_count
        Depth_Image = imread(strcat(DepthFolder,Depth_DIR(j).name));
        Stiffness_Image = imread(strcat(StiffnessFolder,Stiffness_DIR(j).name));
        Mask_Image = imread(strcat(MaskFolder,Mask_DIR(j).name));
        
        %subplot(2,3,1); imshow(Depth_Image);
        %subplot(2,3,2); imshow(Stiffness_Image);
        %subplot(2,3,3); imshow(Mask_Image);
        
        Mask = imgaussfilt(double(Mask_Image),3);
        %subplot(2,3,4); imshow(Mask);
        
        Masked_Depth = floor(255*rescale(double(Depth_Image).*Mask));
        Colored_Depth = ind2rgb(Masked_Depth, jet(256));
        
        Masked_Stiffness = floor(255*rescale(double(Stiffness_Image).*Mask));
        Colored_Stiffness = ind2rgb(Masked_Stiffness, hot(256));
        
        mesh(Masked_Depth*0.5); view(2); colorbar;
        
                
        %imwrite(Colored_Depth,strcat(ColoredDepth_Folder,'ColoredDepth_',string(j-2),'.tiff'));
        %imwrite(Colored_Stiffness,strcat(ColoredStiffness_Folder,'ColoredStiffness_',string(j-2),'.tiff'));
        
        %subplot(2,3,5); imshow(Colored_Depth);
        %subplot(2,3,6); imshow(Colored_Stiffness);
    end
end

%%


%%
index = 3;
folder_index = 1;
root_folder = folder_list(folder_index);
MAT_dir = dir(strcat(root_folder,'MAT/'));
MAT_dir(index).name

mat_file = matfile(strcat(root_folder,'MAT/',MAT_dir(index).name));
mat_file.Properties.Writable = true;

depths = mat_file.depths;

StiffnessMap = max(depths,[],3)-mean(depths,3);
DepthMap = depths(:,:,1);

mat_file.StiffnessMap = StiffnessMap;
mat_file.DepthMap = DepthMap;

mesh(DepthMap); view(2);
xlim([1 1920]);
ylim([1 1216]);

centers = [];

while 1
    r1 = drawrectangle();
    
    if isvalid(r1)
        disp(r1);
        image_width = 256;

        x_center = floor(r1.Position(1)+r1.Position(3)/2);
        y_center = floor(r1.Position(2)+r1.Position(4)/2);
        centers = [centers; x_center y_center];
    else
        close all;
        break;
    end
end

%%
filename = MAT_dir(index).name;
filename_noext = filename(1:size(filename,2)-4);

Figures_Folder = strcat(root_folder,'Figures\');
Depth_Folder = strcat(Figures_Folder,filename_noext,'\Depth\');
Stiffness_Folder = strcat(Figures_Folder,filename_noext,'\Stiffness\');
Mask_Folder = strcat(Figures_Folder,filename_noext,'\Mask\');

mkdir(Figures_Folder);
mkdir(Stiffness_Folder);
mkdir(Depth_Folder);

DepthMap = depths(:,:,1);
StiffnessMap = SegmentedDepth;

for i = 1:size(centers,1)
    x_center = centers(i,1); y_center = centers(i,2);
    x1 = x_center-image_width/2; x2 = x_center+image_width/2-1;
    y1 = y_center-image_width/2; y2 = y_center+image_width/2-1;
    
    px1 = x_center-image_width/8; px2 = x_center+image_width/8-1;
    py1 = y_center-image_width/8; py2 = y_center+image_width/8-1;

    DepthPatch = uint8(255*rescale(DepthMap(py1:py2,px1:px2)));
    CroppedDepth = uint8(255*rescale(DepthMap(y1:y2,x1:x2)));
    CroppedStiffness = uint8(255*rescale(StiffnessMap(y1:y2,x1:x2)));
    
    mean_depth = mean(mean(CroppedDepth));
    element_count = size(CroppedDepth,1)*size(CroppedDepth,2);
    lt_count = sum(sum(lt(CroppedDepth,mean_depth)));
    
    imshow(CroppedDepth);
    
    disp(lt_count > element_count/3);
    
    colorStiffness = ind2rgb(CroppedStiffness, jet(256));
    colorDepth = ind2rgb(CroppedDepth, jet(256));
    
    %imwrite(colorStiffness,strcat(Stiffness_Folder,'Stiffness_',string(i),'.tiff'));
    %imwrite(colorDepth,strcat(Depth_Folder,'Depth_',string(i),'.tiff'));
    
    %subplot(1,2,1); mesh(CroppedDepth); view(2); xlim([1 512]); ylim([1 512]); daspect([1 1 1]);
    %subplot(1,2,2); mesh(CroppedStiffness); view(2); xlim([1 512]); ylim([1 512]); daspect([1 1 1]);
    
    pause;
end

%x2 = floor(r1.Position(1))+floor(r1.Position(3));%
%y1 = floor(r1.Position(2));
%y2 = floor(r1.Position(2))+floor(r1.Position(4));


%%

















%%
folder_index = 1;
root_folder = folder_list(folder_index);
MAT_dir = dir(strcat(root_folder,'MAT/'));
MAT_dir(3).name

mat_file = matfile(strcat(root_folder,'MAT/',MAT_dir(3).name));
mat_file.Properties.Writable = true;

plot(mat_file.intensity_vector)
set(gcf, 'Position', [10 650 2500 300]);
r1 = drawrectangle();

mat_file.first_frame = floor(r1.Position(1));
mat_file.last_frame = floor(r1.Position(1)+r1.Position(3));
close all;

intensity_vector = mat_file.intensity_vector;

mat_file.x = squeeze(mat_file.first_frame:mat_file.last_frame)';
mat_file.y = squeeze(double(mat_file.intensity_vector(mat_file.first_frame:mat_file.last_frame,:)));
x = mat_file.x;
y = mat_file.y;
mat_file.s = OpenDHM.Utils.sinefit(mat_file.x,mat_file.y);

%%
clear all; clc;

folder_list = ["D:\Data\08_U87\10Ekim2020_2\2\"];
folder_index = 1;
root_folder = folder_list(folder_index);
MAT_dir = dir(strcat(root_folder,'MAT/'));
MAT_dir(3).name

mat_file = matfile(strcat(root_folder,'MAT/',MAT_dir(3).name));
mat_file.Properties.Writable = true;
s = mat_file.s;
offset = s(1);
amplitude = s(2);
frequency = s(3);
phase_shift = s(4);
period = 1 / frequency;
frames = mat_file.frames;

step_count = 2;
start_indices = mat_file.first_frame:20:mat_file.last_frame-step_count*period;
depths = zeros(mat_file.width,mat_file.height,size(start_indices,2));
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
    [depth, ~] = OpenDHM.Reconstructor.Reconstruct( ...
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
mat_file.depths = depths;

%%

% Parameters of the sinusoidal function
offset = s(1);
amplitude = s(2);
frequency = s(3);
phase_shift = s(4);
period = 1 / frequency;

y_plot = amplitude * sin(2*pi*frequency*x + phase_shift) + offset;
plot(y); hold on; plot(y_plot);

%% Determine the first and last points

%%
clear all; clc;

input_folder = 'D:\Data\08_U87\10Ekim2020_2\C2C12_Kontrol_1\';
input_dir = dir(input_folder);
filename = strcat(input_folder,input_dir(3).name);

stiffness = OpenDHM.StiffnessCalculator.CalculateStiffness(filename);
%%
mesh(stiffness); view(2);
%%
fl = split(filename,'\');
fn = char(fl(size(fl,1)))
%%
imwrite(rescale(stiffness),strcat(fn,'.tiff'));


%% Here we set the file names
input_folder = 'D:\Data\08_U87\3\10Ekim2020\1\';
output_folder = "G:\Data\01_AcousticVibration\Final\Output\";

input_dir = dir(input_folder);
current_index = 3;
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
%%
%r1 = drawrectangle();

first_frame = 1; % floor(r1.Position(1));
last_frame = frame_count-1; % floor(r1.Position(1)+r1.Position(3));

close all;

%%

% Fit a sinusoidal function over the intensity values
x = first_frame:last_frame;
y = double(squeeze(frames(20,20,first_frame:last_frame)))';
s = OpenDHM.Utils.sinefit(x,y);

% Parameters of the sinusoidal function
offset = s(1);
amplitude = s(2);
frequency = s(3);
phase_shift = s(4);
period = 1 / frequency;

y_plot = amplitude * sin(2*pi*frequency*x + phase_shift) + offset;
plot(y); hold on; plot(y_plot);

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
    [depth, amplitude] = OpenDHM.Reconstructor.Reconstruct( ...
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

%%
depth = max(depths,[],3)-mean(depths,3);
SegmentedDepth = depth;
%%
mesh(SegmentedDepth);
view([0 90]);
r1 = drawrectangle();
disp(r1);
x1 = floor(r1.Position(1));
x2 = floor(r1.Position(1))+floor(r1.Position(3));
y1 = floor(r1.Position(2));
y2 = floor(r1.Position(2))+floor(r1.Position(4));
CroppedDepth = SegmentedDepth(y1:y2,x1:x2);
daspect([1 1 1]);

%%
CroppedDepth = double(rescale(imread('MultiDepth\CroppedDepth3.tiff')));
Mask = imgaussfilt(rescale(rgb2gray(imread('MultiDepth\Mask3.png'))),1);
Mask = Mask(1:size(CroppedDepth,1),1:size(CroppedDepth,2));
mesh(CroppedDepth.*Mask);
view([0 90]);
SegmentedDepth = CroppedDepth.*Mask;
%%
load('trainedVDSR-Epoch-100-ScaleFactors-234.mat');
%%
PlotDepth = CroppedDepth*0.02;

PlotDepth(PlotDepth>1) = 1;
Iycbcr = rgb2ycbcr(repmat(rescale(PlotDepth),[1 1 3]));
Iy = Iycbcr(:,:,1);
Icb = Iycbcr(:,:,2);
Icr = Iycbcr(:,:,3);

Iy_bicubic = imresize(Iy,16,'bicubic');
Icb_bicubic = imresize(Icb,16,'bicubic');
Icr_bicubic = imresize(Icr,16,'bicubic');

Iresidual = activations(net,Iy_bicubic,41);
Iresidual = double(Iresidual);
Isr = Iy_bicubic + Iresidual;
Ivdsr = ycbcr2rgb(cat(3,Isr,Icb_bicubic,Icr_bicubic));
%%
Ivdsr = squeeze(Ivdsr(:,:,1));

add_size = (size(Ivdsr,1)-size(Ivdsr,2))/2;
add_zeros = zeros(size(Ivdsr,1),add_size);
Ivdsr = [add_zeros Ivdsr add_zeros];

mesh(rescale(repelem(Ivdsr(:,:,1),1,1)));
xlim([0 size(Ivdsr,2)]);
ylim([0 size(Ivdsr,1)]);
view([0 90]);
daspect([1 1 1]);
colormap('hot');

%%
load pointsForLineFitting.mat
plot(points(:,1),points(:,2),'o');
hold on
%%
x = first_frame:last_frame;
y = double(squeeze(frames(20,20,first_frame:last_frame)))';

modelLeastSquares = polyfit(points(:,1),points(:,2),1);
x = [min(points(:,1)) max(points(:,1))];
y = modelLeastSquares(1)*x + modelLeastSquares(2);
plot(x,y,'r-')
%%
sampleSize = 2; % number of points to sample per trial
maxDistance = 600; % max allowable distance for inliers

fitLineFcn = @(points) OpenDHM.Utils.sinefit(points(:,1),points(:,2));
%polyfit(points(:,1),points(:,2),1); % fit function using polyfit

evalLineFcn = ...   % distance evaluation function
  @(model, points) sum((points(:,2) - polyval(model, points(:,1))).^2, 2);

points = [x;y];
[modelRANSAC, inlierIdx] = ransac(points,fitLineFcn,evalLineFcn, ...
  sampleSize,maxDistance);
%%
modelInliers = polyfit(x(inlierIdx),y(inlierIdx),1);
%%
inlierPts = points(inlierIdx,:);
x = [min(inlierPts(:,1)) max(inlierPts(:,1))];
y = modelInliers(1)*x + modelInliers(2);
plot(x, y, 'g-')
legend('Noisy points','Least squares fit','Robust fit');
hold off

%%
sampleSize = 2; % number of points to sample per trial
maxDistance = 200000; % max allowable distance for inliers


first_frame = 1; % floor(r1.Position(1));
last_frame = frame_count-1; % floor(r1.Position(1)+r1.Position(3));
x = first_frame:last_frame;
y = double(squeeze(frames(20,20,first_frame:last_frame)))';

fitFcn = @(points) OpenDHM.Utils.sinefit(points(:,1),points(:,2));
evalFcn = @(points,s) sum((points(:,2)-(s(2)*sin(2*pi*s(3)*points(:,1) + s(4))+s(1))).^2,1)

points = [x;y]';
[modelRANSAC, inlierIdx] = ransac(points,fitFcn,evalFcn, ...
  sampleSize,maxDistance);
%%

losses = [];
for f1 = 1:10:floor(last_frame/2)
    x = f1:last_frame;
    y = double(squeeze(frames(20,20,f1:last_frame)))';
    
    losses = [losses; f1 evalFcn(points,fitFcn([x;y]'))];
end
plot(losses(:,1),losses(:,2)); hold on;
plot(losses(:,1),repmat(mean(losses(:,2)),size(losses,1)));
%%
x = first_frame:last_frame;
y = double(squeeze(frames(20,20,first_frame:last_frame)))';

losses = [];
for f2 = floor(size(y,2)):-10:1
    temp_x = x(1:f2);
    temp_y = y(1:f2);
    points = [temp_x;temp_y];

    losses = [losses; f2 evalFcn(points,fitFcn(points'))];
end
plot(losses(:,1),losses(:,2));

%%

first_frame = 1; % floor(r1.Position(1));
last_frame = frame_count-1; % floor(r1.Position(1)+r1.Position(3));
x = first_frame:last_frame;
y = double(squeeze(frames(20,20,first_frame:last_frame)))';

plot(x,y);
[first_point, last_point] = OpenDHM.Regression.FindLimitPoints(x,y);
hold on; scatter([first_point],[y(first_point)]);
pause;
hold on; scatter([last_point],[y(last_point)]);
%%
clear all; clc;

x = [];

for i = 1:1000
    x = [x; linspace(0,i,1000)];
end

mesh(x)