x = 10:10:100;
res1 = [50.1 55.2 58.3 60.4 61.5 62.6 62.7 62.8 62.9 63.4];
res2 = res1 + rand(1,10) + 2;
res3 = res1 + rand(1,10) + 4;
res4 = res1 + rand(1,10) + 6;

color1 = [0.6 0.8 0.5];
plot(x,res1,...
    '-rp',...
    'Color',color1,...
    'LineWidth',2,...
    'MarkerSize',7,...
    'MarkerEdgeColor',color1,...
    'MarkerFaceColor',color1);
hold on;

color2 = color1*0.5;
plot(x,res2,...
    '-gs',...
    'Color',color2,...
    'LineWidth',2,...
    'MarkerSize',7,...
    'MarkerEdgeColor',color2,...
    'MarkerFaceColor',color2);
hold on;

color3 = [1 0.7 0.7];
plot(x,res3,...
    '-bo',...
    'Color',color3,...
    'LineWidth',2,...
    'MarkerSize',7,...
    'MarkerEdgeColor',color3,...
    'MarkerFaceColor',color3);
hold on;
color4 = color3*0.5;
plot(x,res4,...
    '-mx',...
    'Color',color4,...
    'LineWidth',2,...
    'MarkerSize',7,...
    'MarkerEdgeColor',color4,...
    'MarkerFaceColor',color4);

legend(["UCF101 \delta=0.25",...
        "UCF101 \delta=0.50",...
        "JHMDB \delta=0.25",...
        "JHMDB \delta=0.50"],...
    'Location','southeast',...
    'FontSize',12);
grid on;

ylabel("mAP (%)",'FontSize',14)
xlabel("Video observation percentage (%)",'FontSize',14);

%%
datapath = "G:\\Data\\H2O2_Experiments\\";

filenames = dir(path)

FileNames = {};
IntensityVectors = {}

for i = 3:size(filenames,1)
    filename = strcat(path,filenames(i).name);

    v = VideoReader(filename);
    int_vector = FrameParser.GetIntensityVectorFromVideoReader(v,[100,100],1:v.FrameRate*v.Duration-1);
    
    FileNames{i-2} = filename;
    IntensityVectors{i-2} = int_vector;
end

save(strcat(path,'IntensityVectors'),'IntensityVectors','FileNames','XLimits');

%%
XLimits = zeros(size(filenames,1)-2,2);
for i = 1:size(IntensityVectors,2)
    plot(IntensityVectors{i})
    [x,y] = ginput(2);
    XLimits(i,1) = x(1);
    XLimits(i,2) = x(2);
end
%%
for i = 13:13 % size(IntensityVectors,2)
    CurrentFileName = FileNames{i};
    StrippedFileName = extractBetween(CurrentFileName,29,strlength(CurrentFileName)-4);
    
    CurrentDepth = DHMUtility.ReconstructPhaseSteppingVideo(IntensityVectors{i}, ...
                                                            FileNames{i}, ...
                                                            XLimits(i,:));

    FilePath = extractBetween(CurrentFileName,1,28);
    save(strcat(FilePath,StrippedFileName),'CurrentDepth','-v7.3');
end
%%
Depths = DHMUtility.ReconstructPhaseSteppingVideo(IntensityVectors{1}, ...
                                                  FileNames{1}, ...
                                                  XLimits(1,:));
%%
DepthsList = DHMUtility.ReconstructPhaseSteppingVideos(IntensityVectors,FileNames,XLimits);
%%
%load("G:\\Data\\H2O2_Experiments\\Movie-56-Movie Export-01.mat");
%load("G:\\Data\\H2O2_Experiments\\Movie-72-Movie Export-14.mat");
load("G:\\Data\\H2O2_Experiments\\Movie-88-Movie Export-28.mat");
%%
imshow(rescale(CurrentDepth(:,:,1)));
points = ginput(5);
%%
for i = 1:size(points,1)
    plot_line = squeeze(CurrentDepth(floor(points(i,2)),floor(points(i,1)),:));
    plot_line = plot_line - mean(plot_line);
    
    time_info = (1:size(plot_line,1)) * 0.025;
    
    plot(time_info, ...
         plot_line, ...
         'LineWidth',1.2);
     
    xlim([0 max(time_info)]);
    hold on;
end

ylabel("Displacement (um)");
xlabel("Time (s)")

title("Vibration of Cells Treated With 1mM H2O2");
%%


for i = 1:1 %size(IntensityVectors,2)
    CurrentFileName = FileNames{i};
    CurrentVector = IntensityVectors{i};save
    
    v = VideoReader(CurrentFileName);
    last_frame = v.FrameRate * v.Duration;
    Frames = FrameParser.ParseFramesFromVideoReader(v,1:last_frame-1);
    
    y = CurrentVector(XLimits(i,1):XLimits(i,2));
    x = 1:size(y,2);
    
    s = sinefit(x,y)
    period = floor(1/s(3));
    
    StartIndices = ceil(XLimits(i,1)):10:floor(XLimits(i,2))-period;
    Depths = zeros(v.Height,v.Width,size(StartIndices,2));
    
    counter = 1;
    for index = StartIndices
        CurrentDepth = Reconstructor.Reconstruct(double(Frames(:,:,index:index+period)),1);
        mesh(CurrentDepth);
        Depths(:,:,counter) = CurrentDepth;
        counter = counter + 1
    end
end
%%
for i = 1:size(Depths,3)
    mesh(-Depths(:,:,i));
    pause(0.1);
end
%%
for i = 100:100:1000
    for j = 100:100:1000
        plot(squeeze(Depths(i,j,:)));
        hold on;
    end
end

%%
x = 1:627;
y = CurrentVector(XLimits(i,1):XLimits(i,2));
yu = max(y);
yl = min(y);
yr = (yu-yl);                               % Range of ‘y’
yz = y-yu+(yr/2);
zx = x(yz .* circshift(yz,[0 1]) <= 0);     % Find zero-crossings
per = 2*mean(diff(zx));                     % Estimate period
ym = mean(y);                               % Estimate offset
fit = @(b,x)  b(1).*(sin(2*pi*x./b(2) + 2*pi/b(3))) + b(4);    % Function to fit
fcn = @(b) sum((fit(b,x) - y).^2);                              % Least-Squares cost function
s = fminsearch(fcn, [yr;  per;  -1;  ym])                       % Minimise Least-Squares
xp = linspace(min(x),max(x));
figure(1)
plot(x,y,'b',  xp,fit(s,xp), 'r')
grid
%%
% s(1): sine wave amplitude (in units of y)
% s(2): period (in units of x)
% s(3): phase (phase is s(2)/(2*s(3)) in units of x)
% s(4): offset (in units of y)

%%
x = 1:627
y = CurrentVector(XLimits(i,1):XLimits(i,2));
y = lowpass(y,150,1e3)
yu = max(y);
yl = min(y);
yr = (yu-yl);                                                   % Range of ‘y’
yz = y-yu+(yr/2);
zci = @(v) find(v(:).*circshift(v(:), 1, 1) <= 0);              % Returns Approximate Zero-Crossing Indices Of Argument Vector (>= R2016b)
zx = x(zci(yz));                                                % Find zero-crossings
per = 2*mean(diff(zx));                                         % Estimate period
ym = mean(y);                                                   % Estimate offset
fit = @(b,x)  b(1).*(sin(2*pi*x.*b(2) + 2*pi*b(3))) + b(4);     % Function to fit
fcn = @(b) sum((fit(b,x) - y).^2);                              % Least-Squares cost function
s = fminsearch(fcn, [yr;  1/per;  -1;  ym])                     % Minimise Least-Squares
xp = linspace(min(x),max(x));
figure(1)
plot(x,y,'b',  xp,fit(s,xp), 'r')
grid

%%
save('IntensityVectors','IntensityVectors','FileNames');

%% ****************** %%
%   VIDEO PROCESSING   % 
%**********************%
%data_folder = 'G:\\Data\\MechanicalVibrationAt5Hz\\Chip1\\';

data_folder = 'G:\\Data\\H2O2_Experiments\\';

% data_files = [ ...
%     "Sample 1\\Movie-138.avi", ...
%     "Sample 1\\Movie-139.avi", ...
%     "Sample 1\\Movie-140.avi", ...
%     "Sample 1\\Movie-141.avi", ...
%     "Sample 1\\Movie-142.avi", ...
%     "Sample 2\\Movie-143.avi", ...
%     "Sample 2\\Movie-204.avi", ...
%     "Sample 2\\Movie-205.avi", ...
%     "Sample 2\\Movie-206.avi", ...
%     "Sample 2\\Movie-207.avi", ...
%     "Sample 2\\Movie-208.avi", ...
%     "Sample 3\\Movie-142.avi", ...
%     "Sample 3\\Movie-142.avi", ...
%     "Sample 3\\Movie-142.avi", ...
%     "Sample 3\\Movie-142.avi", ...
%     "Sample 3\\Movie-142.avi", ...
%     ];

%data_files = [ ...
%    "Sample 1\\Movie-138.avi", ...
%    "Sample 2\\Movie-204.avi", ...
%    "Sample 3\\Movie-209.avi", ...
%    "Sample 3\\Movie-208.avi", ...
%];

data_files = ["Movie-56-Movie Export-01.avi"];

index = 1;
output_names = ["HUVEC_Output.avi","ONCO_Output.avi","HCT116_Output.avi","MDA_Output.avi"];
step_counts = [1.35,1.65,2.0,2.0];

x_centers = [289,346,409,229];
y_centers = [185,315,294,424];
min_index_list = [1,11,13,13];
max_index_list = [18,35,23,23];
filename = strcat(data_folder, data_files(index));
%%
v = VideoReader(filename);

last_frame = v.FrameRate * v.Duration;

Frames = FrameParser.ParseFramesFromVideoReader(v,1:last_frame-1);
IntensityVector = Frames(100,100,:);
plot(squeeze(IntensityVector))
%%
[Depth,Amp] = Reconstructor.Reconstruct( ...
    double(Frames(:,:,112:225)), ...
    step_counts(index));

%%
Depths = zeros(1216,1920,40);

for ss = 1.65:1.65
counter = 1;
%step_counts = [1.4,1.6,2.0,1.2];

step_count = 67;
for i = 117:10:217
    [Depth,Amp] = Reconstructor.Reconstruct( ...
        double(Frames(:,:,i:i+step_count-1)), ...
        step_counts(index));
    
    Depths(:,:,counter) = Depth;
    counter = counter + 1;
end

subplot(1,2,1);
mesh(Depths(:,:,1));
title(string(ss));
%pause(0.5);
end
%%
cell_positions = [ ...
    100,28;
    126,116;
    149,257;
    297,143;
    368,15;
    359,281;
    468,237;
    625,134;
    602,531
];

bead_positions = [
    537,286;
    474,527;
    170,418
];

%%
xval = 1:171;
xval = xval * 0.6/170

for i = 6:6
    disp = squeeze(Depths(cell_positions(i,2),cell_positions(i,1),:));
    disp_diff = disp - mean(disp);
    
    plot(xval,disp_diff(20:190),'LineWidth',1.2);
    %plot(squeeze(Depths(cell_positions(i,2),cell_positions(i,1),:)));
    hold on;
end


for i = 2:2
    disp = squeeze(Depths(bead_positions(i,2),bead_positions(i,1),:));
    disp_diff = disp - mean(disp);
    
    plot_data = lowpass(disp_diff(44:214),250,1e3)
    
    plot(xval,plot_data,'LineWidth',1.2);
    %plot(squeeze(Depths(cell_positions(i,2),cell_positions(i,1),:)));
    hold on;
end

ylabel("Displacement (um)");
xlabel("Time (s)");

legend(["Micro Bead Displacement", ...
    "Cell Membrane Displacement"])

%%
x_start = x_centers(index) - 120; x_end = x_centers(index) + 80 -1;
y_start = y_centers(index) - 120; y_end = y_centers(index) + 80 - 1;

frame_count = 40;
[max_value,max_index] = max(squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count)))));
[min_value,min_index] = min(squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count)))));
%%
subplot(1,3,1);
mesh(Depths(x_start:x_end,y_start:y_end,min_index_list(index)));
zlim([-6 max_value]);
view([60 35]);
subplot(1,3,2);
mesh(Depths(x_start:x_end,y_start:y_end,max_index_list(index)));
zlim([-6 max_value]);
view([60 35]);
subplot(1,3,3);
plot(squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count)))),'-','color',[0,0,1],'linewidth',1);

%%
write_video = 0;

if write_video
    writerObj = VideoWriter(output_names(index));
    writerObj.FrameRate = 5;% open the video writer
    open(writerObj);
end

frame_count = 1;
F = {};

for i = 1:40
    clf;
    subplot(1,2,1);
    mesh(Depths(x_start:x_end,y_start:y_end,i));
    zlim([-4 15]);
    subplot(1,2,2);
    plot(squeeze(max(max(Depths(x_start:x_end,y_start:y_end,:)))), ...
        ':','color',[0.7,0.7,0.7],'linewidth',1);
    hold on;
    plot(squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:i)))), ...
        '-','color',[0,0,1],'linewidth',1);
    hold on;
    scatter(i,max(max(Depths(x_start:x_end,y_start:y_end,i))),'filled');
    pause(0.1);
    
    if write_video
        frame = getframe(gcf);
        writeVideo(writerObj,frame);
    end
end

if write_video
    close(writerObj);
end
%%
MinDepth1 = Depths(x_start:x_end,y_start:y_end,min_index_list(index));
MaxDepth1 = Depths(x_start:x_end,y_start:y_end,max_index_list(index));
DepthList1 = squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count))));
%%
MinDepth2 = -Depths(x_start:x_end,y_start:y_end,min_index_list(index));
MaxDepth2 = -Depths(x_start:x_end,y_start:y_end,max_index_list(index));
DepthList2 = squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count))));
%%
MinDepth3 = -Depths(x_start:x_end,y_start:y_end,min_index_list(index));
MaxDepth3 = Depths(x_start:x_end,y_start:y_end,max_index_list(index));
DepthList3 = squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count))));
%%
MinDepth4 = -Depths(x_start:x_end,y_start:y_end,min_index_list(index));
MaxDepth4 = -Depths(x_start:x_end,y_start:y_end,max_index_list(index));
DepthList4 = squeeze(max(max(Depths(x_start:x_end,y_start:y_end,1:frame_count))));
%%
subplot(4,3,1); mesh(MinDepth1); colorbar; zlabel('Depth (um)');
subplot(4,3,2); mesh(MaxDepth1); colorbar; zlabel('Depth (um)');
title('HUVEC Cell Line');
subplot(4,3,3); plot(DepthList1); ylabel('Displacement (um)')

subplot(4,3,4); mesh(MinDepth2); colorbar; zlabel('Depth (um)');
subplot(4,3,5); mesh(MaxDepth2); colorbar; zlabel('Depth (um)');
title('HCT-116 Cell Line');
subplot(4,3,6); plot(DepthList2); ylabel('Displacement (um)')

subplot(4,3,7); mesh(MinDepth3); colorbar; zlabel('Depth (um)');
subplot(4,3,8); mesh(MaxDepth3); colorbar; zlabel('Depth (um)');
title('ONCO-DG-1 Cell Line');
subplot(4,3,9); plot(DepthList3); ylabel('Displacement (um)')

subplot(4,3,10); mesh(MinDepth4); colorbar; zlabel('Depth (um)');
subplot(4,3,11); mesh(MaxDepth4); colorbar; zlabel('Depth (um)');
title('MDA-MB-231 Cell Line');
subplot(4,3,12); plot(DepthList4); ylabel('Displacement (um)')

%%
for i = 29:61+29
    mkdir(string(i));
end
%%
%%

%%
mask_folder = 'C:\\Users\\rv\\Desktop\\RV\\116E743\\Data\\Vibration\\Masks\\';

imwrite(rescale(Depths(:,:,1)), mask_folder + "Sample2_DepthMap.png");
%%
for i = 1:40
    subplot(1,2,1);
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
%%
for i = 1:61
    for j = 0:49
        image_filename = strcat("image_",string(29),"_",string(j),".png");
        image_filename2 = strcat("image_",string(i+29),"_",string(j),".png");
        copyfile(image_filename,strcat(string(i+29),"\\",image_filename2));
    end
end
%%
for i = 11:90
    frames = zeros(2048,2448,50);
    
    for j = 0:49
        image_filename = strcat(string(i),"\\image_",string(i),"_",string(j),".png");

        frames(:,:,j+1) = rgb2gray(imread(image_filename));
    end
    
    Depth = Reconstructor.Reconstruct(double(frames(:,:,:)),0.9);
    mesh(-Depth);
    view([0 90]);
    ylim([0 2048]);
    xlim([0 2448]);
    frame = getframe(gcf);
    imwrite(frame.cdata,strcat("Depths\\",string(i),".tiff"));
end

%%
data_folder = "C:\Users\rv\Desktop\data\";
data_dir = dir(data_folder);

Ints0 = zeros(608,960,size(data_dir,1)-3);

for i = 3:size(data_dir,1)
    I = imread(strcat(data_folder,data_dir(i).name));
    I = imresize(squeeze(I(:,:,1)),0.5);
    Ints0(:,:,i-2) = rescale(I);
end
%%
Ints1 = zeros(size(Ints0));

for i = 1:size(Ints0,3)
    [NA,I_filtered] = BM3D(1,Ints0(:,:,i),120);
    Ints1(:,:,i) = I_filtered;
end
%%
Depth0 = Reconstructor.Reconstruct(double(Ints0(:,:,1:100)),1);
Depth1 = Reconstructor.Reconstruct(double(Ints1(:,:,1:100)),1);
subplot(1,2,1); mesh(Depth0);
subplot(1,2,2); mesh(Depth1);
%%
indices = [1 2 3 4 5];

Ints = {Ints0,Ints1};

for i = 1:2
for j = 1:5
    CurrentInt = Ints{i};
    hAxis = subplot(2,5,(i-1)*5+j); imshow(CurrentInt(:,:,indices(j)));

    pos = get( hAxis, 'Position' )
    set( hAxis, 'Position', pos-[0.028*(j-1) -0.3*(i-1) 0 0] ) ;
end
end