datapath = "G:\\Data\\MechanicalVibrationAt5Hz\\Chip1\\";

filenames = dir(datapath);

FileNames = {};
IntensityVectors = {};

for i = 3:3
    filename = strcat(datapath,filenames(i).name);

    v = VideoReader(filename);
    int_vector = FrameParser.GetIntensityVectorFromVideoReader(v,[100,100],1:v.FrameRate*v.Duration-1);
    
    FileNames{i-2} = filename;
    IntensityVectors{i-2} = int_vector;
end

XLimits = zeros(size(filenames,1)-2,2);

SelectLimits = 1;
if SelectLimits
    for i = 1:size(IntensityVectors,2)
        plot(IntensityVectors{i})
        [x,y] = ginput(2);
        XLimits(i,1) = x(1);
        XLimits(i,2) = x(2);
    end
end

save(strcat(datapath,'IntensityVectors'),'IntensityVectors','FileNames','XLimits');

%%
%
extract_indices = 1:1;

for i = extract_indices
    CurrentFileName = FileNames{i};
    StrippedFileName = extractBetween(CurrentFileName,29,strlength(CurrentFileName)-4);
    
    CurrentDepth = DHMUtility.ReconstructPhaseSteppingVideo(IntensityVectors{i}, ...
                                                            FileNames{i}, ...
                                                            XLimits(i,:));

    FilePath = extractBetween(CurrentFileName,1,28);
    save(strcat(FilePath,StrippedFileName),'CurrentDepth','-v7.3');
end

%%
%
load(strcat(datapath,"IntensityVectors.mat"));
%%
imshow(rescale(CurrentDepth(:,:,1)));
points = ginput(1);

for i = 1:size(points,1)
    plot_line = squeeze(CurrentDepth(floor(points(i,2)),floor(points(i,1)),:));
    plot_line = plot_line - mean(plot_line);
    
    time_info = (1:size(plot_line,1)) * 0.025;
    
    plot_line = lowpass(plot_line,150,1e3);
    
    plot(time_info, ...
         plot_line, ...
         'LineWidth',1.2);
    
    xlim([0 max(time_info)]);
    hold on;
end

ylabel("Displacement (um)");
xlabel("Time (s)")
title("Vibration of Microbeads");

%%
i=1
for Width = 10:10:10
%Width = 8;
PlotMatrix = CurrentDepth( ...
    floor(points(i,2))-Width:floor(points(i,2))+Width, ...
    floor(points(i,1))-Width:floor(points(i,1))+Width,:);

PlotMatrix = mean(PlotMatrix,1);
PlotMatrix = squeeze(mean(PlotMatrix,2));

plot(PlotMatrix)
hold on;
end
%%
beadBW = imread('beadBW2.png');
cellBW = imread('cellBW.png');
%%
B = imgaussfilt(CurrentDepth);

x = 257; dx = 50; y = 147; dy = 50;
%x = 352; dx = 50; y = 430; dy = 50;

beadDepth = B(x-dx:x+dx-1,y-dy:y+dy-1,i);
cellDepth = B(x-dx:x+dx-1,y-dy:y+dy-1,i);

%imwrite(rescale(B(x-dx:x+dx-1,y-dy:y+dy-1,i)),'cell.png');
%imshow(rescale(B(x-dx:x+dx-1,y-dy:y+dy-1,i)));

mesh(B(:,:,1));
xlim([0 size(CurrentDepth,1)]);
ylim([0 size(CurrentDepth,2)]);
%%
x = 352; dx = 15; y = 430; dy = 15;
beadDepth = CurrentDepth(x-dx:x+dx-1,y-dy:y+dy-1,81);
beadDepth(beadDepth < 0) = 0;

mesh_data = beadDepth.*double(beadBW(50-dx:50+dx-1,50-dy:50+dy-1,1));
mesh_data = mesh_data ./ max(max(mesh_data));

st = strel('square',2)

mesh_data = imerode(mesh_data,st);
mesh_data = imdilate(mesh_data,st);
mesh_data = imresize(mesh_data,8);

xdata = (1:size(mesh_data,1)) * 0.025;
ydata = (1:size(mesh_data,2)) * 0.025;
[xydata1 xydata2] = meshgrid(xdata,ydata);

mesh(xydata1,xydata2,mesh_data * 6.5);

set(gca,'FontSize',13);

colormap('hot');
view(az,el);
zlabel('Thickness (um)');
%%
beadDepth = CurrentDepth(x-dx:x+dx-1,y-dy:y+dy-1,101);
beadDepth(beadDepth < 0) = 0;

mesh_data = imgaussfilt(beadDepth.*double(beadBW(50-dx:50+dx-1,50-dy:50+dy-1,1)));
mesh_data = mesh_data ./ max(max(mesh_data));

st = strel('square',2)

mesh_data = imerode(mesh_data,st);
mesh_data = imdilate(mesh_data,st);
mesh_data = imresize(mesh_data,8);

xdata = (1:size(mesh_data,1)) * 0.025;
ydata = (1:size(mesh_data,2)) * 0.025;
[xydata1 xydata2] = meshgrid(xdata,ydata);

mesh(xydata1,xydata2,mesh_data * 7.8);

set(gca,'FontSize',13);
colormap('hot');
view(az,el);
zlabel('Thickness (um)');
%%
x = 257; dx = 50; y = 147; dy = 50;
cellDepth = CurrentDepth(x-dx:x+dx-1,y-dy:y+dy-1,81);
cellDepth(cellDepth < 0) = 0;

mesh_data = imgaussfilt(cellDepth.*double(cellBW(:,:,1)));
mesh_data = mesh_data ./ max(max(mesh_data));

st = strel('square',2)

mesh_data = imerode(mesh_data,st);
mesh_data = imdilate(mesh_data,st);
mesh_data = imresize(mesh_data,8);

xdata = (1:size(mesh_data,1)) * 0.025;
ydata = (1:size(mesh_data,2)) * 0.025;
[xydata1 xydata2] = meshgrid(xdata,ydata);

mesh(xydata1,xydata2,mesh_data * 15.5);

set(gca,'FontSize',16);
colormap('hot');
view(az,el);
zlabel('Thickness (um)');
%%
cellDepth = CurrentDepth(x-dx:x+dx-1,y-dy:y+dy-1,101);
cellDepth(cellDepth < 0) = 0;

mesh_data = imgaussfilt(cellDepth.*double(cellBW(:,:,1)));
mesh_data = mesh_data ./ max(max(mesh_data));

st = strel('square',2)

mesh_data = imerode(mesh_data,st);
mesh_data = imdilate(mesh_data,st);
mesh_data = imresize(mesh_data,8);

xdata = (1:size(mesh_data,1)) * 0.025;
ydata = (1:size(mesh_data,2)) * 0.025;
[xydata1 xydata2] = meshgrid(xdata,ydata);

mesh(xydata1,xydata2,mesh_data * 17.7);

set(gca,'FontSize',13);
colormap('hot');
view(az,el);
zlabel('Thickness (um)');
%%
CurrentVector = squeeze(CurrentDepth(floor(points(i,2)),floor(points(i,1)),:));
y = CurrentVector(ceil(XLimits(1,1)):200)';
x = (1:size(y,2)) * 0.025;

y=y-mean(y);
s = sinefit(x,y);

SineP = s;
xx=x(1):(x(2)-x(1))/10:x(end);%better resolution
plot(x,y,xx,SineP(1)+SineP(2)*sin(2*pi*SineP(3)*xx+SineP(4)),'r--','LineWidth',1.2);
legend(["Measured response","Fitted theoretical response"])

xlim([0 max(x)])

ylabel("Displacement (um)");
xlabel("Time (s)")
title("Vibration of Microbeads");