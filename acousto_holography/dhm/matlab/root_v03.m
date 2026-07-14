asdasd


%% ****************** %%
%   VIDEO PROCESSING   % 
%**********************%
data_folder = 'G:\Data\01_AcousticVibration\temp\';
data_files = [ ...
    "Movie-292-Movie Export-01.avi", ...
    "Movie-295-Movie Export-03.avi", ...
    "Movie-298-Movie Export-06.avi", ...
    "temp\Movie-314-Movie Export-21.avi", ...
    "temp\Movie-304-Movie Export-11.avi", ...
    "Sample3_1Hz_2Vpp\\Sample3_1Hz_2Vpp_Step.avi"];

filename = strcat(data_folder, data_files(5));
%%
v = VideoReader(filename);

last_frame = v.FrameRate * v.Duration;

Frames = FrameParser.ParseFramesFromVideoReader(v,1:3:last_frame);
IntensityVector = Frames(100,100,:);
plot(squeeze(IntensityVector))

%%
Depths = zeros(512,512,40);

counter = 1;

step_count = 25;
for i = 113:50:577
    [Depth, Amp] = Reconstructor.Reconstruct(double(Frames(:,:,i:i+step_count-1)),2.0);
    
    Depths(:,:,counter) = Depth;
    counter = counter + 1;
end
%%
%%
CurrentDepth = Depth;
normalized_depth = (CurrentDepth-min(min(CurrentDepth)))/max(max(CurrentDepth-min(min(CurrentDepth))));
factor = 1.57;
mesh(normalized_depth*factor);
view([0 90]);
colormap('hot');
xlim([0 512]);
ylim([0 512]);
h = colorbar;
set(get(h,'title'),'string','kPa');
%%
mask_folder = 'C:\\Users\\rv\\Desktop\\RV\\116E743\\Data\\Vibration\\Masks\\';

imwrite(rescale(Depths(:,:,1)), mask_folder + "Sample2_DepthMap.png");
%%
for i = 1:40
    mesh(Depths(:,:,i));
    pause(0.1);
end
%%
mask_folder = 'C:\Users\rv\Desktop\RV\116E743\Data\Vibration\Masks\';

Sample1_Cell1_Mask = imread(mask_folder + "Sample1_Cell1_Mask.png");
Sample1_Cell2_Mask = imread(mask_folder + "Sample1_Cell2_Mask.png");
Sample2_Cell1_Mask = imread(mask_folder + "Sample2_Cell1_Mask.png");
Sample2_Cell2_Mask = imread(mask_folder + "Sample2_Cell2_Mask.png");

current_mask = logical(rgb2gray(Sample2_Cell1_Mask));

BW_rep = logical(repmat(current_mask(1:512,1:512,:),[1,1,40]));
Depths_masked = Depths .* BW_rep;

%%
for i = 1:40
    mesh(Depths_masked(:,:,i));
    pause(0.1);
end
%%
Depths_mean = mean(abs(Depths_masked),3);
mesh(Depths_mean);
%%
cell_regions = regionprops(current_mask,'centroid','MajorAxisLength','MinorAxisLength');

x_start = floor(cell_regions.Centroid(1) - cell_regions.MinorAxisLength * 0.66);
x_end = ceil(cell_regions.Centroid(1) + cell_regions.MinorAxisLength * 0.66);
y_start = floor(cell_regions.Centroid(2) - cell_regions.MajorAxisLength * 0.66);
y_end = ceil(cell_regions.Centroid(2) + cell_regions.MajorAxisLength * 0.66);

mesh(Depths_mean(y_start:y_end,x_start:x_end));